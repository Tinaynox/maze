//////////////////////////////////////////
//
// Maze Engine
// Copyright (C) 2021 Dmitriy "Tinaynox" Nosov (tinaynox@gmail.com)
//
// This software is provided 'as-is', without any express or implied warranty.
// In no event will the authors be held liable for any damages arising from the use of this software.
//
// Permission is granted to anyone to use this software for any purpose,
// including commercial applications, and to alter it and redistribute it freely,
// subject to the following restrictions:
//
// 1. The origin of this software must not be misrepresented;
//    you must not claim that you wrote the original software.
//    If you use this software in a product, an acknowledgment
//    in the product documentation would be appreciated but is not required.
//
// 2. Altered source versions must be plainly marked as such,
//    and must not be misrepresented as being the original software.
//
// 3. This notice may not be removed or altered from any source distribution.
//
//////////////////////////////////////////


//////////////////////////////////////////
#include "MazeUIHeader.hpp"
#include "maze-ui/ecs/components/MazeEditBox2D.hpp"
#include "maze-ui/ecs/components/MazeUIElement2D.hpp"
#include "maze-graphics/managers/MazeGraphicsManager.hpp"
#include "maze-core/managers/MazeAssetManager.hpp"
#include "maze-core/ecs/MazeEntity.hpp"
#include "maze-core/ecs/components/MazeTransform2D.hpp"
#include "maze-core/ecs/components/MazeStaticName.hpp"
#include "maze-core/ecs/MazeEcsWorld.hpp"
#include "maze-core/ecs/events/MazeEcsCoreEvents.hpp"
#include "maze-core/managers/MazeSystemManager.hpp"
#include "maze-core/helpers/MazeTextHelper.hpp"
#include "maze-graphics/managers/MazeMaterialManager.hpp"
#include "maze-graphics/ecs/helpers/MazeSpriteHelper.hpp"
#include "maze-ui/ecs/events/MazeEcsUIEvents.hpp"
#include "maze-graphics/MazeMesh.hpp"
#include "maze-graphics/MazeSubMesh.hpp"
#include "maze-graphics/MazeVertexArrayObject.hpp"
#include "maze-graphics/managers/MazeGraphicsManager.hpp"
#include "maze-graphics/loaders/mesh/MazeLoaderOBJ.hpp"
#include "maze-graphics/MazeRenderMesh.hpp"
#include "maze-graphics/ecs/components/MazeMeshRenderer.hpp"
#include "maze-graphics/ecs/components/MazeMeshRendererInstanced.hpp"


//////////////////////////////////////////
namespace Maze
{
    //////////////////////////////////////////
    // Class EditBox2D
    //
    //////////////////////////////////////////
    MAZE_IMPLEMENT_METACLASS_WITH_PARENT(EditBox2D, Component,
        MAZE_IMPLEMENT_METACLASS_PROPERTY(bool, selected, false, getSelected, setSelected),
        MAZE_IMPLEMENT_METACLASS_PROPERTY(ComponentPtr, systemTextRenderer, ComponentPtr(), getTextRendererComponent, setTextRenderer),
        MAZE_IMPLEMENT_METACLASS_PROPERTY(ComponentPtr, cursorRenderer, ComponentPtr(), getCursorRendererComponent, setCursorRenderer),
        MAZE_IMPLEMENT_METACLASS_PROPERTY(String, text, String(), getText, setText),
        MAZE_IMPLEMENT_METACLASS_PROPERTY(U8, editBoxFlags, 0, getEditBoxFlags, setEditBoxFlags),
        MAZE_IMPLEMENT_METACLASS_PROPERTY(EntityId, eventReceiverEid, c_invalidEntityId, getEventReceiverEid, setEventReceiverEid));

    //////////////////////////////////////////
    MAZE_IMPLEMENT_MEMORY_ALLOCATION_BLOCK(EditBox2D);

    //////////////////////////////////////////
    EditBox2D::EditBox2D()
        : m_selected(false)
        , m_cursorBlinkTimer(0.0f)
        , m_cursorBlinkTime(0.5f)
        , m_cursorBlink(false)
    {
    }

    //////////////////////////////////////////
    S32 EditBox2D::s_selectedEditBoxCount = 0;

    //////////////////////////////////////////
    EditBox2D::~EditBox2D()
    {
        if (m_selected)
            --s_selectedEditBoxCount;

        InputManager::GetInstancePtr()->eventText.unsubscribe(this);
        InputManager::GetInstancePtr()->eventKeyboard.unsubscribe(this);

        if (m_UIElement2D)
        {
            m_UIElement2D->eventCursorPressIn.unsubscribe(this);
            m_UIElement2D->eventCursorPressOut.unsubscribe(this);
            m_UIElement2D->eventCursorReleaseOut.unsubscribe(this);
            m_UIElement2D->eventFocusChanged.unsubscribe(this);
            m_UIElement2D->eventPressedChanged.unsubscribe(this);
            m_UIElement2D->eventClick.unsubscribe(this);
        }
    }

    //////////////////////////////////////////
    EditBox2DPtr EditBox2D::Create()
    {
        EditBox2DPtr object;
        MAZE_CREATE_AND_INIT_SHARED_PTR(EditBox2D, object, init());
        return object;
    }

    //////////////////////////////////////////
    bool EditBox2D::init()
    {
        return true;
    }

    //////////////////////////////////////////
    void EditBox2D::update(F32 _dt)
    {
        if (m_cursorRenderer && m_textRenderer && m_textRenderer->getTransform())
        {
            Vec2F const& textAreaSize = m_textRenderer->getTransform()->getSize();
            if (textAreaSize != m_cursorTextAreaSize)
                updateCursorRendererPosition();
        }

        if (isTextInputAvailable())
        {
            m_cursorBlinkTimer += Math::Min(_dt, 1.0f/20.0f);
            if (m_cursorBlinkTimer >= m_cursorBlinkTime)
            {
                m_cursorBlinkTimer -= m_cursorBlinkTime;
                m_cursorBlink = !m_cursorBlink;
                updateCursorRendererEnabled();
            }
        }
    }

    //////////////////////////////////////////
    void EditBox2D::notifyText(InputEventTextData const& _event)
    {
        if (!isTextInputAvailable())
            return;

        switch (_event.type)
        {
            case InputEventTextType::Input:
            {
                insertTextAtCursor(_event.textUtf8, strlen(_event.textUtf8));
                break;
            }
            default:
            {
                break;
            }
        }
    }

    //////////////////////////////////////////
    void EditBox2D::notifyKeyboard(InputEventKeyboardData const& _event)
    {
        if (!isTextInputAvailable())
            return;

        switch (_event.type)
        {
            case InputEventKeyboardType::KeyDown:
            {
                switch (_event.keyCode)
                {
                    case KeyCode::Backspace:
                    {
                        deleteSymbolBeforeCursor();
                        break;
                    }
                    case KeyCode::Delete:
                    {
                        deleteSymbolAtCursor();
                        break;
                    }
                    case KeyCode::Left:
                    {
                        moveCursor(-1, _event.isControlDown());
                        break;
                    }
                    case KeyCode::Right:
                    {
                        moveCursor(1, _event.isControlDown());
                        break;
                    }
                    case KeyCode::Up:
                    {
                        if (isMultiline())
                            moveCursorRows(-1);
                        break;
                    }
                    case KeyCode::Down:
                    {
                        if (isMultiline())
                            moveCursorRows(1);
                        break;
                    }
                    case KeyCode::Home:
                    {
                        if (isMultiline() && !_event.isControlDown())
                            setCursorPosition(findLineStart(m_cursorPosition));
                        else
                            setCursorPosition(0);
                        break;
                    }
                    case KeyCode::End:
                    {
                        if (isMultiline() && !_event.isControlDown())
                            setCursorPosition(findLineEnd(m_cursorPosition));
                        else
                            setCursorPosition(m_textUtf8.size());
                        break;
                    }
                    case KeyCode::Escape:
                    {
                        if (isMultiline())
                            setSelected(false);
                        break;
                    }
                    case KeyCode::C:
                    {
                        if (_event.isControlDown() && SystemManager::GetInstancePtr())
                            SystemManager::GetInstancePtr()->setClipboardString(m_textUtf8);
                        break;
                    }
                    case KeyCode::X:
                    {
                        if (_event.isControlDown() && SystemManager::GetInstancePtr())
                        {
                            SystemManager::GetInstancePtr()->setClipboardString(m_textUtf8);
                            setText(String());
                        }
                        break;
                    }
                    case KeyCode::V:
                    {
                        if (_event.isControlDown() && SystemManager::GetInstancePtr())
                            insertTextAtCursor(SystemManager::GetInstancePtr()->getClipboardAsString());
                        break;
                    }
                    case KeyCode::Enter:
                    {
                        if (isMultiline() && !_event.isControlDown())
                        {
                            Char const lineBreak = '\n';
                            insertTextAtCursor(&lineBreak, 1);
                            break;
                        }

                        if (!(m_editBoxFlags & U8(EditBoxFlags::DontDeselectOnTextInput)))
                            setSelected(false);

                        eventTextInput(this);
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }

                break;
            }
            default:
                break;
        }
    }

    //////////////////////////////////////////
    void EditBox2D::processEntityAwakened()
    {
        m_transform = getEntityRaw()->ensureComponent<Transform2D>();
        m_UIElement2D = getEntityRaw()->ensureComponent<UIElement2D>();
        m_UIElement2D->setCaptureCursorHits(true);
        
        m_UIElement2D->eventCursorPressIn.subscribe(this, &EditBox2D::notifyCursorPressIn);
        m_UIElement2D->eventCursorPressOut.subscribe(this, &EditBox2D::notifyCursorPressOut);
        m_UIElement2D->eventCursorReleaseOut.subscribe(this, &EditBox2D::notifyCursorReleaseOut);
        m_UIElement2D->eventFocusChanged.subscribe(this, &EditBox2D::notifyFocusChanged);
        m_UIElement2D->eventPressedChanged.subscribe(this, &EditBox2D::notifyPressedChanged);
        m_UIElement2D->eventClick.subscribe(this, &EditBox2D::notifyClick);

        // Subscribed here rather than in init() - init() only runs when the component is
        // constructed via EditBox2D::Create(), but not when it's cloned as part of an entity
        // copy (Entity::createCopy(), used eg. by prefab-based popups), which would otherwise
        // silently produce an edit box that never receives text/keyboard input.
        InputManager::GetInstancePtr()->eventText.subscribe(this, &EditBox2D::notifyText);
        InputManager::GetInstancePtr()->eventKeyboard.subscribe(this, &EditBox2D::notifyKeyboard);
    }

    //////////////////////////////////////////
    void EditBox2D::processEvent(Event* _event)
    {
        if (_event->getEventUID() == ClassInfo<EntityPostCopyEvent>::UID())
        {
            // Remap the event receiver to the copied entity
            EntityPostCopyEvent* postCopyEvent = _event->castRaw<EntityPostCopyEvent>();
            if (m_eventReceiverEid != c_invalidEntityId)
            {
                for (auto const& entityData : postCopyEvent->copyData.getEntities())
                {
                    if (entityData.first->getId() == m_eventReceiverEid)
                    {
                        m_eventReceiverEid = entityData.second->getId();
                        break;
                    }
                }
            }
        }
    }

    //////////////////////////////////////////
    void EditBox2D::notifyCursorPressIn(Vec2F const& _positionOS, CursorInputEvent& _inputEvent)
    {
        if (!m_textRenderer || !m_textRenderer->getTransform() || !m_transform)
            return;

        Vec2F positionWS = m_transform->getWorldTransform().transform(_positionOS);
        Vec2F positionTextLocal = m_textRenderer->getTransform()->getWorldTransform().inversed().transform(positionWS);

        Size symbolIndex = m_textRenderer->getSymbolIndexAtPosition(positionTextLocal);
        setCursorPosition(TextHelper::GetOffsetOfSymbolIndexUTF8(m_textUtf8, symbolIndex));
    }

    //////////////////////////////////////////
    void EditBox2D::notifyCursorPressOut(CursorInputEvent& _inputEvent)
    {
        setSelected(false);
    }

    //////////////////////////////////////////
    void EditBox2D::notifyCursorReleaseOut(CursorInputEvent& _inputEvent)
    {
        setSelected(false);
    }

    //////////////////////////////////////////
    void EditBox2D::notifyFocusChanged(bool _focused)
    {
        eventFocusChanged(this, _focused);
    }

    //////////////////////////////////////////
    void EditBox2D::notifyPressedChanged(bool _pressed)
    {
        if (_pressed)
        {
            setSelected(true);
        }
        else
        {
            resetBlinkTimer();
        }

        updateCursorRendererEnabled();

        eventPressedChanged(this, _pressed);
    }

    //////////////////////////////////////////
    void EditBox2D::notifyClick(Vec2F const& _positionOS, CursorInputEvent& _inputEvent)
    {
        eventClick(this, _inputEvent);
    }

    //////////////////////////////////////////
    void EditBox2D::setSelected(bool _selected)
    {
        if (m_selected == _selected)
            return;

        m_selected = _selected;

        if (m_selected)
        {
            ++s_selectedEditBoxCount;
            resetBlinkTimer();
        }
        else
        {
            --s_selectedEditBoxCount;
        }

        updateCursorRendererEnabled();

        eventSelectedChanged(this, m_selected);

        if (getEntityRaw() && getEntityRaw()->getEcsWorld())
        {
            EntityId receiverEid = (m_eventReceiverEid != c_invalidEntityId) ? m_eventReceiverEid : getEntityId();
            getEntityRaw()->getEcsWorld()->sendEvent<EditBox2DSelectedChangedEvent>(
                receiverEid, getEntityId(), m_selected);
        }
    }

    //////////////////////////////////////////
    void EditBox2D::setText(String const& _textUtf8)
    {
        if (m_textUtf8 == _textUtf8)
            return;

        m_textUtf8 = _textUtf8;
        m_cursorPosition = m_textUtf8.size();

        processTextChanged();
    }

    //////////////////////////////////////////
    void EditBox2D::setCursorPosition(Size _position)
    {
        m_cursorPosition = TextHelper::SnapToSymbolOffsetUTF8(m_textUtf8, _position);

        resetBlinkTimer();
        updateCursorRendererPosition();
        updateCursorRendererEnabled();
    }

    //////////////////////////////////////////
    void EditBox2D::insertTextAtCursor(CString _textUtf8, Size _size)
    {
        m_cursorPosition = TextHelper::SnapToSymbolOffsetUTF8(m_textUtf8, m_cursorPosition);
        Size insertStart = m_cursorPosition;

        CString it = _textUtf8;
        CString end = _textUtf8 + _size;
        while (it < end)
        {
            U32 codepoint = 0;
            it = TextHelper::DecodeUTF8ToUTF32(it, end, codepoint);

            bool isLineBreak = codepoint == '\n' && isMultiline();
            bool isControl = !isLineBreak && (codepoint < 32 || (codepoint >= 127 && codepoint < 160));
            if (isControl || !utf8::internal::is_code_point_valid(codepoint))
                continue;

            Char encoded[4];
            Size encodedSize = Size(utf8::append(codepoint, encoded) - encoded);
            m_textUtf8.insert(m_cursorPosition, encoded, encodedSize);
            m_cursorPosition += encodedSize;
        }

        if (m_cursorPosition == insertStart)
            return;

        processTextChanged();
    }

    //////////////////////////////////////////
    void EditBox2D::deleteSymbolBeforeCursor()
    {
        m_cursorPosition = TextHelper::SnapToSymbolOffsetUTF8(m_textUtf8, m_cursorPosition);
        if (m_cursorPosition == 0)
            return;

        Size prevSymbolOffset = TextHelper::GetPrevSymbolOffsetUTF8(m_textUtf8, m_cursorPosition);
        m_textUtf8.erase(prevSymbolOffset, m_cursorPosition - prevSymbolOffset);
        m_cursorPosition = prevSymbolOffset;

        processTextChanged();
    }

    //////////////////////////////////////////
    void EditBox2D::deleteSymbolAtCursor()
    {
        m_cursorPosition = TextHelper::SnapToSymbolOffsetUTF8(m_textUtf8, m_cursorPosition);
        if (m_cursorPosition >= m_textUtf8.size())
            return;

        Size nextSymbolOffset = TextHelper::GetNextSymbolOffsetUTF8(m_textUtf8, m_cursorPosition);
        m_textUtf8.erase(m_cursorPosition, nextSymbolOffset - m_cursorPosition);

        processTextChanged();
    }

    //////////////////////////////////////////
    void EditBox2D::moveCursor(S32 _delta, bool _wordJump)
    {
        Size pos = TextHelper::SnapToSymbolOffsetUTF8(m_textUtf8, m_cursorPosition);

        if (_wordJump)
        {
            if (_delta < 0)
            {
                while (pos > 0 && m_textUtf8[pos - 1] == ' ') --pos;
                while (pos > 0 && m_textUtf8[pos - 1] != ' ') --pos;
            }
            else if (_delta > 0)
            {
                while (pos < m_textUtf8.size() && m_textUtf8[pos] != ' ') ++pos;
                while (pos < m_textUtf8.size() && m_textUtf8[pos] == ' ') ++pos;
            }
        }
        else
        {
            if (_delta < 0)
                pos = TextHelper::GetPrevSymbolOffsetUTF8(m_textUtf8, pos);
            else if (_delta > 0)
                pos = TextHelper::GetNextSymbolOffsetUTF8(m_textUtf8, pos);
        }

        setCursorPosition(pos);
    }
    
    //////////////////////////////////////////
    void EditBox2D::moveCursorRows(S32 _rowsDelta)
    {
        if (!m_textRenderer || _rowsDelta == 0)
            return;

        Size symbolIndex = TextHelper::GetSymbolIndexAtOffsetUTF8(m_textUtf8, m_cursorPosition);
        Vec2F symbolPosition = m_textRenderer->getSymbolPosition(symbolIndex);
        symbolPosition.y -= (F32)_rowsDelta * (F32)m_textRenderer->getFontSize();

        Size targetSymbolIndex = m_textRenderer->getSymbolIndexAtPosition(symbolPosition);
        setCursorPosition(TextHelper::GetOffsetOfSymbolIndexUTF8(m_textUtf8, targetSymbolIndex));
    }

    //////////////////////////////////////////
    Size EditBox2D::findLineStart(Size _offset) const
    {
        Size offset = Math::Min(_offset, m_textUtf8.size());
        while (offset > 0 && m_textUtf8[offset - 1] != '\n')
            --offset;

        return offset;
    }

    //////////////////////////////////////////
    Size EditBox2D::findLineEnd(Size _offset) const
    {
        Size offset = Math::Min(_offset, m_textUtf8.size());
        while (offset < m_textUtf8.size() && m_textUtf8[offset] != '\n')
            ++offset;

        return offset;
    }

    //////////////////////////////////////////
    void EditBox2D::updateTextRenderer()
    {
        if (!m_textRenderer)
            return;

        m_textRenderer->setText(m_textUtf8);
    
    }

    //////////////////////////////////////////
    void EditBox2D::updateCursorRendererPosition()
    {
        if (!m_cursorRenderer)
            return;

        if (!m_textRenderer)
            return;

        if (m_textRenderer->getTransform())
            m_cursorTextAreaSize = m_textRenderer->getTransform()->getSize();

        Size symbolIndex = TextHelper::GetSymbolIndexAtOffsetUTF8(m_textUtf8, m_cursorPosition);
        Vec2F cursorPosition = m_textRenderer->getSymbolPosition(symbolIndex);
        if (m_cursorRenderer->getTransform())
            m_cursorRenderer->getTransform()->setLocalPosition(cursorPosition);
    }

    //////////////////////////////////////////
    void EditBox2D::updateCursorRendererEnabled()
    {
        if (!m_cursorRenderer)
            return;

        bool cursorEnabled = isTextInputAvailable() && m_cursorBlink;
        if (m_cursorRenderer->getMeshRenderer())
            m_cursorRenderer->getMeshRenderer()->setEnabled(cursorEnabled);
        else
        {
            MeshRendererInstanced* meshRendererInstanced = m_cursorRenderer->getEntityRaw()->getComponentRaw<MeshRendererInstanced>();
            if (meshRendererInstanced)
                meshRendererInstanced->setEnabled(cursorEnabled);
        }
    }

    //////////////////////////////////////////
    void EditBox2D::processTextChanged()
    {
        resetBlinkTimer();
        updateTextRenderer();
        updateCursorRendererPosition();
        updateCursorRendererEnabled();

        eventTextChanged(this, m_textUtf8);

        if (getEntityRaw() && getEntityRaw()->getEcsWorld())
        {
            EntityId receiverEid = (m_eventReceiverEid != c_invalidEntityId) ? m_eventReceiverEid : getEntityId();
            getEntityRaw()->getEcsWorld()->sendEvent<EditBox2DTextChangedEvent>(
                receiverEid, getEntityId());
        }
    }

    //////////////////////////////////////////
    void EditBox2D::setHorizontalAlignment(HorizontalAlignment2D _alignment)
    {
        m_textRenderer->setHorizontalAlignment(_alignment);
        
        resetBlinkTimer();
        updateCursorRendererPosition();
    }

    //////////////////////////////////////////
    void EditBox2D::setVerticalAlignment(VerticalAlignment2D _alignment)
    {
        m_textRenderer->setVerticalAlignment(_alignment);
        
        resetBlinkTimer();
        updateCursorRendererPosition();
    }

    //////////////////////////////////////////
    void EditBox2D::processAppear()
    {
        if (m_textRenderer && !m_cursorRenderer)
            createCursorRenderer();

        updateTextRenderer();
        updateCursorRendererPosition();
        updateCursorRendererEnabled();
    }

    //////////////////////////////////////////
    void EditBox2D::createCursorRenderer()
    {
        if (!m_textRenderer || !m_textRenderer->getTransform())
            return;

        if (!getEntityRaw() || !getEntityRaw()->getEcsScene())
            return;

        RenderSystemPtr const& renderSystem = GraphicsManager::GetInstancePtr()->getDefaultRenderSystem();
        if (!renderSystem)
            return;

        F32 fontSize = (F32)m_textRenderer->getFontSize();
        F32 cursorHeight = fontSize + 4.0f;
        F32 descent = (0.5f * (cursorHeight - fontSize) - 1);

        SpriteRenderer2DPtr cursorRenderer = SpriteHelper::CreateSprite(
            m_textRenderer->getColor(),
            Vec2F(1.0f, cursorHeight),
            Vec2F::c_zero,
            renderSystem->getMaterialManager()->getSpriteMaterial(),
            m_textRenderer->getTransform(),
            getEntityRaw()->getEcsScene(),
            Vec2F::c_zero,
            Vec2F(0.0f, descent / cursorHeight));

        cursorRenderer->getEntityRaw()->ensureComponent<StaticName>()->setStaticName("Cursor");

        // Runtime-created helper - keep it out of the serialized data
        for (auto const& componentData : cursorRenderer->getEntityRaw()->getComponents())
            componentData.second->setFlag(Component::Flags::SerializationDisabled, true);

        setCursorRenderer(cursorRenderer);
    }

    //////////////////////////////////////////
    COMPONENT_SYSTEM_EVENT_HANDLER(EditBox2DAppear,
        {},
        {},
        EntityAddedToSampleEvent const& _event,
        Entity* _entity,
        EditBox2D* _editBox2D)
    {
        _editBox2D->processAppear();
    }

} // namespace Maze
//////////////////////////////////////////
