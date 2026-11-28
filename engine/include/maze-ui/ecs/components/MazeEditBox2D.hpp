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
#pragma once
#if (!defined(_MazeEditBox2D_hpp_))
#define _MazeEditBox2D_hpp_


//////////////////////////////////////////
#include "maze-ui/MazeUIHeader.hpp"
#include "maze-core/ecs/MazeComponent.hpp"
#include "maze-graphics/MazeRenderSystem.hpp"
#include "maze-graphics/ecs/components/MazeAbstractTextRenderer2D.hpp"
#include "maze-graphics/ecs/components/MazeSpriteRenderer2D.hpp"
#include "maze-ui/ecs/components/MazeUIElement2D.hpp"
#include "maze-core/managers/MazeInputManager.hpp"
#include "maze-core/ecs/MazeComponentSystemHolder.hpp"


//////////////////////////////////////////
namespace Maze
{
    //////////////////////////////////////////
    MAZE_USING_MANAGED_SHARED_PTR(RenderMesh);
    MAZE_USING_SHARED_PTR(EditBox2D);
    MAZE_USING_SHARED_PTR(Transform2D);
    MAZE_USING_SHARED_PTR(UIElement2D);


    //////////////////////////////////////////
    // Class EditBox2D
    //
    //////////////////////////////////////////
    class MAZE_UI_API EditBox2D
        : public Component
        , public MultiDelegateCallbackReceiver
    {
    public:

        //////////////////////////////////////////
        MAZE_DECLARE_METACLASS_WITH_PARENT(EditBox2D, Component);

        //////////////////////////////////////////
        MAZE_DECLARE_MEMORY_ALLOCATION(EditBox2D);

        //////////////////////////////////////////
        friend class Entity;
        friend void EditBox2DAppear(EntityAddedToSampleEvent const&, Entity*, EditBox2D*);

        //////////////////////////////////////////
        enum class MAZE_UI_API EditBoxFlags : U8
        {
            DontDeselectOnTextInput = MAZE_BIT(0),
            Multiline = MAZE_BIT(1)
        };

    public:

        //////////////////////////////////////////
        virtual ~EditBox2D();

        //////////////////////////////////////////
        static EditBox2DPtr Create();


        //////////////////////////////////////////
        void update(F32 _dt);


        //////////////////////////////////////////
        Transform2DPtr const& getTransform() const { return m_transform; }

        //////////////////////////////////////////
        UIElement2DPtr const& getUIElement() const { return m_UIElement2D; }
            
        //////////////////////////////////////////
        inline bool getFocused() const { return m_UIElement2D->getFocused(); }


        //////////////////////////////////////////
        inline bool getSelected() const { return m_selected; }

        //////////////////////////////////////////
        void setSelected(bool _selected);


        //////////////////////////////////////////
        inline U8 getEditBoxFlags() const { return m_editBoxFlags; }

        //////////////////////////////////////////
        inline void setEditBoxFlags(U8 _flags) { m_editBoxFlags = _flags; }

        //////////////////////////////////////////
        inline void setEditBoxFlag(EditBoxFlags _flag, bool _value)
        {
            if (_value)
                setEditBoxFlags(m_editBoxFlags | static_cast<U8>(_flag));
            else
                setEditBoxFlags(m_editBoxFlags & ~static_cast<U8>(_flag));
        }


        //////////////////////////////////////////
        inline void setTextRenderer(AbstractTextRenderer2DPtr const& _systemTextRenderer)
        {
            if (m_textRenderer == _systemTextRenderer)
                return;

            m_textRenderer = _systemTextRenderer;

            updateTextRenderer();
            updateCursorRendererPosition();
        }

        //////////////////////////////////////////
        inline AbstractTextRenderer2DPtr const& getTextRenderer() const { return m_textRenderer; }

        //////////////////////////////////////////
        inline void setTextRenderer(ComponentPtr _avatar)
        {
            if (_avatar)
            {
                MAZE_DEBUG_BP_RETURN_IF(!_avatar->getMetaClass()->isInheritedFrom<AbstractTextRenderer2D>());
                setTextRenderer(_avatar->cast<AbstractTextRenderer2D>());
            }
            else
            {
                setTextRenderer(AbstractTextRenderer2DPtr());
            }
        }

        //////////////////////////////////////////
        inline ComponentPtr getTextRendererComponent() const { return m_textRenderer; }


        //////////////////////////////////////////
        inline void setCursorRenderer(SpriteRenderer2DPtr const& _cursorRenderer)
        {
            if (m_cursorRenderer == _cursorRenderer)
                return;

            m_cursorRenderer = _cursorRenderer;

            updateCursorRendererPosition();
            updateCursorRendererEnabled();
        }

        //////////////////////////////////////////
        inline SpriteRenderer2DPtr const& getCursorRenderer() const { return m_cursorRenderer; }

        //////////////////////////////////////////
        inline void setCursorRenderer(ComponentPtr _component)
        {
            if (_component)
            {
                MAZE_DEBUG_BP_RETURN_IF(_component->getClassUID() != ClassInfo<SpriteRenderer2D>::UID());
                setCursorRenderer(_component->cast<SpriteRenderer2D>());
            }
            else
            {
                setCursorRenderer(SpriteRenderer2DPtr());
            }
        }

        //////////////////////////////////////////
        inline ComponentPtr getCursorRendererComponent() const { return m_cursorRenderer; }


        //////////////////////////////////////////
        void setText(String const& _textUtf8);

        //////////////////////////////////////////
        inline void setText(CString _textUtf8) { setText(String(_textUtf8)); }

        //////////////////////////////////////////
        inline String const& getText() const { return m_textUtf8; }


        //////////////////////////////////////////
        inline Size getCursorPosition() const { return m_cursorPosition; }

        //////////////////////////////////////////
        void setCursorPosition(Size _position);

        //////////////////////////////////////////
        void insertTextAtCursor(CString _textUtf8, Size _size);

        //////////////////////////////////////////
        inline void insertTextAtCursor(String const& _textUtf8) { insertTextAtCursor(_textUtf8.c_str(), _textUtf8.size()); }

        //////////////////////////////////////////
        void deleteSymbolBeforeCursor();

        //////////////////////////////////////////
        void deleteSymbolAtCursor();

        //////////////////////////////////////////
        void moveCursor(S32 _delta, bool _wordJump = false);

        //////////////////////////////////////////
        void moveCursorRows(S32 _rowsDelta);

        //////////////////////////////////////////
        inline bool isMultiline() const { return (m_editBoxFlags & U8(EditBoxFlags::Multiline)) != 0; }


        //////////////////////////////////////////
        inline void addChar(char _char) { insertTextAtCursor(&_char, 1); }

        //////////////////////////////////////////
        inline void popChar() { deleteSymbolBeforeCursor(); }

        //////////////////////////////////////////
        inline bool isTextInputAvailable()
        {
            return getSelected() && !getUIElement()->getPressed();
        }

        //////////////////////////////////////////
        // Returns true if any EditBox2D in the application is currently selected for text editing.
        // Use this to skip global keyboard shortcuts (hotkeys, camera controls, etc) while the user is typing.
        static inline bool IsTextInputActive() { return s_selectedEditBoxCount > 0; }

        //////////////////////////////////////////
        void setHorizontalAlignment(HorizontalAlignment2D _alignment);

        //////////////////////////////////////////
        void setVerticalAlignment(VerticalAlignment2D _alignment);


        //////////////////////////////////////////
        inline void setEventReceiverEid(EntityId const& _value) { m_eventReceiverEid = _value; }

        //////////////////////////////////////////
        inline EntityId const& getEventReceiverEid() const { return m_eventReceiverEid; }


    public:

        MultiDelegate<EditBox2D*, CursorInputEvent const&> eventClick;
        MultiDelegate<EditBox2D*, bool> eventFocusChanged;
        MultiDelegate<EditBox2D*, bool> eventPressedChanged;
        MultiDelegate<EditBox2D*, bool> eventSelectedChanged;
        MultiDelegate<EditBox2D*> eventTextInput;
        MultiDelegate<EditBox2D*, String const&> eventTextChanged;

    protected:

        //////////////////////////////////////////
        EditBox2D();

        //////////////////////////////////////////
        using Component::init;
        
        //////////////////////////////////////////
        bool init();

        //////////////////////////////////////////
        void notifyText(InputEventTextData const& _event);

        //////////////////////////////////////////
        void notifyKeyboard(InputEventKeyboardData const& _event);

        //////////////////////////////////////////
        virtual void processEntityAwakened() MAZE_OVERRIDE;

        //////////////////////////////////////////
        virtual void processEvent(Event* _event) MAZE_OVERRIDE;

        //////////////////////////////////////////
        void notifyCursorPressIn(Vec2F const& _positionOS, CursorInputEvent& _inputEvent);

        //////////////////////////////////////////
        void notifyCursorPressOut(CursorInputEvent& _inputEvent);

        //////////////////////////////////////////
        void notifyCursorReleaseOut(CursorInputEvent& _inputEvent);

        //////////////////////////////////////////
        void notifyFocusChanged(bool _focused);

        //////////////////////////////////////////
        void notifyPressedChanged(bool _pressed);

        //////////////////////////////////////////
        void notifyClick(Vec2F const& _positionOS, CursorInputEvent& _inputEvent);

        //////////////////////////////////////////
        Size findLineStart(Size _offset) const;

        //////////////////////////////////////////
        Size findLineEnd(Size _offset) const;

        //////////////////////////////////////////
        void updateTextRenderer();

        //////////////////////////////////////////
        void updateCursorRendererPosition();

        //////////////////////////////////////////
        void updateCursorRendererEnabled();

        //////////////////////////////////////////
        void processTextChanged();

        //////////////////////////////////////////
        inline void resetBlinkTimer()
        {
            m_cursorBlink = true;
            m_cursorBlinkTimer = 0.0f;
        }

        //////////////////////////////////////////
        void processAppear();

        //////////////////////////////////////////
        // Creates a default blink cursor based on the text renderer look
        void createCursorRenderer();

    protected:
        Transform2DPtr m_transform;
        UIElement2DPtr m_UIElement2D;
        AbstractTextRenderer2DPtr m_textRenderer;
        SpriteRenderer2DPtr m_cursorRenderer;

        String m_textUtf8;
        Size m_cursorPosition = 0;

        Vec2F m_cursorTextAreaSize = Vec2F::c_zero;

        bool m_selected;

        U8 m_editBoxFlags = 0;

        F32 m_cursorBlinkTimer;
        F32 m_cursorBlinkTime;
        bool m_cursorBlink;

        EntityId m_eventReceiverEid = c_invalidEntityId;

        static S32 s_selectedEditBoxCount;
    };


} // namespace Maze
//////////////////////////////////////////


#endif // _MazeEditBox2D_hpp_
//////////////////////////////////////////
