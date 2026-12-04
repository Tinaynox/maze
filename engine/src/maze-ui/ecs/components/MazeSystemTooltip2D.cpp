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
#include "maze-ui/ecs/components/MazeSystemTooltip2D.hpp"
#include "maze-ui/ecs/components/MazeUIElement2D.hpp"
#include "maze-ui/ecs/components/MazeTextRenderer2D.hpp"
#include "maze-ui/ecs/helpers/MazeUIHelper.hpp"
#include "maze-ui/managers/MazeUIManager.hpp"
#include "maze-ui/managers/MazeFontMaterialManager.hpp"
#include "maze-core/ecs/MazeEntity.hpp"
#include "maze-core/ecs/MazeEcsScene.hpp"
#include "maze-core/ecs/components/MazeName.hpp"
#include "maze-core/ecs/MazeComponentSystemHolder.hpp"
#include "maze-core/ecs/components/MazeTransform2D.hpp"
#include "maze-core/ecs/events/MazeEcsCoreEvents.hpp"
#include "maze-graphics/ecs/components/MazeCanvas.hpp"
#include "maze-graphics/ecs/components/MazeSpriteRenderer2D.hpp"
#include "maze-graphics/ecs/components/MazeAbstractTextRenderer2D.hpp"
#include "maze-graphics/ecs/components/MazeRenderMask.hpp"
#include "maze-graphics/ecs/helpers/MazeSpriteHelper.hpp"
#include "maze-graphics/managers/MazeMaterialManager.hpp"
#include "maze-graphics/MazeSprite.hpp"
#include "maze-core/math/MazeMath.hpp"
#include "maze-core/managers/MazeInputManager.hpp"


//////////////////////////////////////////
namespace Maze
{
    //////////////////////////////////////////
    static S32 const c_tooltipZ = 1000000;
    static F32 const c_tooltipGap = 4.0f;
    static F32 const c_tooltipTextWidthMax = 380.0f;
    static U32 const c_tooltipFontSize = 12u;
    static Vec2F const c_tooltipPadding = Vec2F(9.0f, 6.0f);
    static F32 const c_tooltipPanelPixelsPerUnitMultiplier = 2.0f;
    static F32 const c_tooltipShadowPixelsPerUnitMultiplier = 4.0f;
    static F32 const c_tooltipShadowSpread = 7.0f;
    static F32 const c_tooltipShadowDrop = 2.0f;
    static ColorU32 const c_tooltipPanelColor = ColorU32(74, 78, 92, 255);
    static ColorU32 const c_tooltipFlatPanelColor = ColorU32(38, 40, 47, 250);
    static ColorU32 const c_tooltipShadowColor = ColorU32(0, 0, 0, 150);
    static ColorU32 const c_tooltipTextColor = ColorU32(228, 230, 236, 255);


    //////////////////////////////////////////
    static SpriteRenderer2DPtr CreateTooltipBackground(
        SpritePtr const& _sprite,
        F32 _pixelsPerUnitMultiplier,
        ColorU32 const& _color,
        Vec2F const& _position,
        S32 _z,
        Transform2DPtr const& _parent,
        EcsScene* _scene)
    {
        SpriteRenderer2DPtr background = SpriteHelper::CreateSprite(
            _sprite,
            Vec2F::c_zero,
            _position,
            MaterialManager::GetCurrentInstance()->getSpriteMaterial(),
            _parent,
            _scene,
            Vec2F::c_zero,
            Vec2F::c_zero);
        background->setColor(_color);
        background->setPixelsPerUnitMultiplier(_pixelsPerUnitMultiplier);
        background->getTransform()->setZ(_z);

        return background;
    }


    //////////////////////////////////////////
    // Class SystemTooltip2D
    //
    //////////////////////////////////////////
    MAZE_IMPLEMENT_METACLASS_WITH_PARENT(SystemTooltip2D, Component,
        MAZE_IMPLEMENT_METACLASS_PROPERTY(String, text, String(), getText, setText),
        MAZE_IMPLEMENT_METACLASS_PROPERTY(F32, delay, 0.5f, getDelay, setDelay));

    //////////////////////////////////////////
    MAZE_IMPLEMENT_MEMORY_ALLOCATION_BLOCK(SystemTooltip2D);


    //////////////////////////////////////////
    SystemTooltip2D::SystemTooltip2D()
    {
    }

    //////////////////////////////////////////
    SystemTooltip2D::~SystemTooltip2D()
    {
        unsubscribeElement();
        destroyView();
    }

    //////////////////////////////////////////
    SystemTooltip2DPtr SystemTooltip2D::Create()
    {
        SystemTooltip2DPtr object;
        MAZE_CREATE_AND_INIT_SHARED_PTR(SystemTooltip2D, object, init());
        return object;
    }

    //////////////////////////////////////////
    bool SystemTooltip2D::init()
    {
        return true;
    }

    //////////////////////////////////////////
    void SystemTooltip2D::processEntityAwakened()
    {
        m_transform = getEntityRaw()->ensureComponent<Transform2D>();
        unsubscribeElement();
        m_element = getEntityRaw()->getComponent<UIElement2D>();
        if (m_element)
            m_element->eventFocusChanged.subscribe(this, &SystemTooltip2D::notifyFocusChanged);
    }

    //////////////////////////////////////////
    void SystemTooltip2D::notifyFocusChanged(bool _focused)
    {
        if (!_focused)
        {
            m_hoverTime = 0.0f;
            hide();
        }
    }

    //////////////////////////////////////////
    void SystemTooltip2D::unsubscribeElement()
    {
        if (m_element)
            m_element->eventFocusChanged.unsubscribe(this);
    }

    //////////////////////////////////////////
    void SystemTooltip2D::processComponentRemoved()
    {
        unsubscribeElement();
        m_element.reset();
        destroyView();
    }

    //////////////////////////////////////////
    void SystemTooltip2D::setText(String const& _text)
    {
        if (m_text == _text)
            return;

        m_text = _text;

        if (m_viewText)
        {
            m_viewText->setText(m_text);
            m_viewLayoutDirty = true;
        }
    }

    //////////////////////////////////////////
    void SystemTooltip2D::update(F32 _dt)
    {
        InputManager* inputManager = InputManager::GetInstancePtr();
        bool anyCursorButtonDown = inputManager && (
            inputManager->getCursorButtonState(0, 0) ||
            inputManager->getCursorButtonState(0, 1) ||
            inputManager->getCursorButtonState(0, 2));

        bool hovered = m_element && m_element->getFocused() && !m_element->getPressed() && !anyCursorButtonDown && !m_text.empty();
        if (!hovered)
        {
            m_hoverTime = 0.0f;
            hide();
            return;
        }

        m_hoverTime += _dt;
        if (m_hoverTime >= m_delay)
            show();
    }

    //////////////////////////////////////////
    void SystemTooltip2D::show()
    {
        if (!m_viewEntity && !createView())
            return;

        m_viewEntity->setActiveSelf(true);

        if (m_viewLayoutDirty)
            updateViewLayout();

        updateViewPosition();
    }

    //////////////////////////////////////////
    void SystemTooltip2D::hide()
    {
        if (m_viewEntity && m_viewEntity->getActiveSelf())
            m_viewEntity->setActiveSelf(false);
    }

    //////////////////////////////////////////
    bool SystemTooltip2D::createView()
    {
        Canvas* canvas = m_transform ? m_transform->getLastTrunkComponent<Canvas>() : nullptr;
        EcsScene* scene = getEntityRaw()->getEcsScene();
        if (!canvas || !scene)
            return false;

        Transform2DPtr canvasTransform = canvas->getEntityRaw()->getComponent<Transform2D>();

        m_viewEntity = scene->createEntity("Tooltip");
        m_viewTransform = m_viewEntity->ensureComponent<Transform2D>();
        m_viewTransform->setParent(canvasTransform);
        m_viewTransform->setAnchor(Vec2F::c_zero);
        m_viewTransform->setPivot(Vec2F(0.0f, 1.0f));
        m_viewTransform->setZ(c_tooltipZ);

        UIManager* uiManager = UIManager::GetInstancePtr();
        SpritePtr const& panelSprite = uiManager->getTooltipPanelSprite();
        SpritePtr const& shadowSprite = uiManager->getTooltipShadowSprite();

        SpriteRenderer2DPtr shadow;
        if (shadowSprite)
        {
            shadow = CreateTooltipBackground(
                shadowSprite,
                c_tooltipShadowPixelsPerUnitMultiplier,
                c_tooltipShadowColor,
                Vec2F(-c_tooltipShadowSpread, -c_tooltipShadowSpread - c_tooltipShadowDrop),
                1,
                m_viewTransform,
                scene);
            m_viewShadowTransform = shadow->getTransform();
        }

        SpriteRenderer2DPtr panel = CreateTooltipBackground(
            panelSprite,
            c_tooltipPanelPixelsPerUnitMultiplier,
            panelSprite ? c_tooltipPanelColor : c_tooltipFlatPanelColor,
            Vec2F::c_zero,
            2,
            m_viewTransform,
            scene);
        m_viewPanelTransform = panel->getTransform();

        m_viewText = UIHelper::CreateTextOrSystemText(
            m_text.c_str(),
            FontMaterialManager::GetInstancePtr()->getDefaultFontMaterial(),
            c_tooltipFontSize,
            HorizontalAlignment2D::Left,
            VerticalAlignment2D::Top,
            Vec2F::c_zero,
            Vec2F(c_tooltipPadding.x, -c_tooltipPadding.y),
            m_viewTransform,
            scene,
            Vec2F(0.0f, 1.0f),
            Vec2F(0.0f, 1.0f));
        m_viewText->setColor(c_tooltipTextColor);
        m_viewText->setPixelPerfect(true);

        m_viewTextTransform = m_viewText->getEntityRaw()->ensureComponent<Transform2D>();
        m_viewTextTransform->setZ(3);

        if (RenderMask* renderMask = getEntityRaw()->getComponentRaw<RenderMask>())
        {
            S32 mask = renderMask->getMask();

            if (shadow)
                shadow->getEntityRaw()->ensureComponent<RenderMask>()->setMask(mask);

            panel->getEntityRaw()->ensureComponent<RenderMask>()->setMask(mask);
            m_viewText->getEntityRaw()->ensureComponent<RenderMask>()->setMask(mask);
        }

        m_viewLayoutDirty = true;

        return true;
    }

    //////////////////////////////////////////
    void SystemTooltip2D::updateViewLayout()
    {
        TextRenderer2D* textRenderer = m_viewText->castRaw<TextRenderer2D>();

        if (textRenderer)
            textRenderer->setWidthPolicy(TextRenderer2DWidthPolicy::None);

        m_viewText->enableFlag(AbstractTextRenderer2D::Flags::MeshDataDirty);
        Vec2F textSize = m_viewText->calculatePreferredSize();
        F32 textWidth = Math::Ceil(textSize.x);

        if (textRenderer && textWidth > c_tooltipTextWidthMax)
        {
            m_viewTextTransform->setSize(Vec2F(c_tooltipTextWidthMax, 0.0f));
            textRenderer->setWidthPolicy(TextRenderer2DWidthPolicy::WordWrap);
            textRenderer->enableFlag(AbstractTextRenderer2D::Flags::MeshDataDirty);

            textSize = textRenderer->calculatePreferredSize();
            textWidth = c_tooltipTextWidthMax;
        }

        F32 textHeight = Math::Ceil(textSize.y);
        m_viewTextTransform->setSize(Vec2F(textWidth, textHeight));

        Vec2F viewSize = Vec2F(Math::Ceil(textSize.x), textHeight) + c_tooltipPadding * 2.0f;
        m_viewTransform->setSize(viewSize);
        m_viewPanelTransform->setSize(viewSize);

        if (m_viewShadowTransform)
            m_viewShadowTransform->setSize(viewSize + Vec2F(c_tooltipShadowSpread * 2.0f));

        m_viewLayoutDirty = false;
    }

    //////////////////////////////////////////
    // Below the element, flipped above it or shifted left if it doesn't fit into the canvas
    void SystemTooltip2D::updateViewPosition()
    {
        Transform2D* canvasTransform = m_viewTransform ? m_viewTransform->getParent().get() : nullptr;
        if (!canvasTransform || !m_transform)
            return;

        TMat toCanvas = canvasTransform->getWorldTransform().inversed().transform(m_transform->getWorldTransform());
        Vec2F elementBottomLeft = toCanvas.transform(Vec2F::c_zero);
        Vec2F elementTopLeft = toCanvas.transform(Vec2F(0.0f, m_transform->getHeight()));

        Vec2F const& viewSize = m_viewTransform->getSize();
        Vec2F const& canvasSize = canvasTransform->getSize();

        Vec2F position(elementBottomLeft.x, elementBottomLeft.y - c_tooltipGap);
        if (position.y - viewSize.y < 0.0f)
            position.y = elementTopLeft.y + c_tooltipGap + viewSize.y;

        position.x = Math::Clamp(position.x, 0.0f, Math::Max(0.0f, canvasSize.x - viewSize.x));

        m_viewTransform->setLocalPosition(Math::Round(position));
    }

    //////////////////////////////////////////
    void SystemTooltip2D::destroyView()
    {
        if (m_viewEntity && m_viewEntity->getEcsWorld())
            m_viewEntity->removeFromEcsWorld();

        m_viewEntity.reset();
        m_viewTransform.reset();
        m_viewPanelTransform.reset();
        m_viewShadowTransform.reset();
        m_viewTextTransform.reset();
        m_viewText.reset();
    }


    //////////////////////////////////////////
    COMPONENT_SYSTEM_EVENT_HANDLER(SystemTooltip2DUpdate,
        {},
        {},
        UpdateEvent const& _event,
        Entity* _entity,
        SystemTooltip2D* _tooltip)
    {
        _tooltip->update(_event.getDt());
    }

} // namespace Maze
//////////////////////////////////////////
