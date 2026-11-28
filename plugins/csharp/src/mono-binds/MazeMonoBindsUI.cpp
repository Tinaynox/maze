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
#include "MazeCSharpHeader.hpp"
#include "maze-plugin-csharp/mono-binds/MazeMonoBindsUI.hpp"
#include "maze-plugin-csharp/ecs/components/MazeMonoBehaviour.hpp"
#include "maze-plugin-csharp/mono/MazeMonoEngine.hpp"
#include "maze-core/assets/MazeAssetUnitId.hpp"
#include "maze-core/system/MazeSystemCursor.hpp"
#include "maze-core/managers/MazeSystemCursorManager.hpp"
#include "maze-editor-tools/helpers/MazeGizmosHelper.hpp"
#include "maze-ui/ecs/components/MazeUIElement2D.hpp"
#include "maze-ui/ecs/components/MazeInputSystem2D.hpp"
#include "maze-core/ecs/MazeEcsWorld.hpp"
#include "maze-ui/ecs/components/MazeUITweenTransitionAlpha.hpp"
#include "maze-ui/ecs/components/MazeUITweenTransitionScale.hpp"
#include "maze-ui/ecs/components/MazeUITweenTransitionTranslation.hpp"
#include "maze-ui/ecs/components/MazeTextRenderer2D.hpp"
#include "maze-ui/ecs/components/MazeEditBox2D.hpp"
#include "maze-ui/ecs/components/MazeSystemTooltip2D.hpp"
#include "maze-graphics/ecs/components/MazeAbstractTextRenderer2D.hpp"
#include "maze-ui/ecs/components/MazeLayout2D.hpp"
#include "maze-ui/ecs/components/MazeVerticalLayout2D.hpp"
#include "maze-ui/ecs/components/MazeHorizontalLayout2D.hpp"


//////////////////////////////////////////
namespace Maze
{

    //////////////////////////////////////////
    inline void UIElement2DSetFlags(Component* _component, S32 _flags)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UIElement2D);
        _component->castRaw<UIElement2D>()->setFlags(_flags);
    }

    //////////////////////////////////////////
    inline void UIElement2DGetFlags(Component* _component, S32& _outFlags)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UIElement2D);
        _outFlags = _component->castRaw<UIElement2D>()->getFlags();
    }

    //////////////////////////////////////////
    inline void UIElement2DSetFocused(Component* _component, bool _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UIElement2D);
        _component->castRaw<UIElement2D>()->setFocused(_value);
    }

    //////////////////////////////////////////
    inline void UIElement2DGetFocused(Component* _component, bool& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UIElement2D);
        _outValue = _component->castRaw<UIElement2D>()->getFocused();
    }

    //////////////////////////////////////////
    inline void UIElement2DSetPressed(Component* _component, bool _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UIElement2D);
        _component->castRaw<UIElement2D>()->setPressed(_value);
    }

    //////////////////////////////////////////
    inline void UIElement2DGetPressed(Component* _component, bool& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UIElement2D);
        _outValue = _component->castRaw<UIElement2D>()->getPressed();
    }


    //////////////////////////////////////////
    inline bool UIElement2DTraceElement(
        Component* _component,
        Vec2F const& _renderTargetCoords,
        MonoArray* _ignoreEntityIds)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(UIElement2D, false);

        EcsWorld* ecsWorld = _component->getEntityRaw()->getEcsWorld();
        if (!ecsWorld)
            return false;

        CursorElementTraceParams traceParams;
        if (_ignoreEntityIds)
        {
            Size count = (Size)mono_array_length(_ignoreEntityIds);
            for (Size i = 0; i < count; ++i)
            {
                S32 eid = mono_array_get(_ignoreEntityIds, S32, i);
                if (eid != 0)
                    traceParams.ignoreElements.insert(EntityId(eid));
            }
        }

        bool result = false;
        ecsWorld->requestInclusiveSample<InputSystem2D>()->query(
            [&](Entity*, InputSystem2D* _inputSystem)
            {
                if (!result)
                    result = _inputSystem->traceElement(
                        _component->castRaw<UIElement2D>(),
                        _renderTargetCoords,
                        traceParams);
            });

        return result;
    }

    //////////////////////////////////////////
    inline void UIElement2DRefreshCursorFocus(Component* _component)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UIElement2D);

        EcsWorld* ecsWorld = _component->getEntityRaw()->getEcsWorld();
        if (!ecsWorld)
            return;

        ecsWorld->requestInclusiveSample<InputSystem2D>()->query(
            [&](Entity*, InputSystem2D* _inputSystem)
            {
                _inputSystem->refreshCursorFocus();
            });
    }


    //////////////////////////////////////////
    inline MonoString* TextRenderer2DGetText(Component* _component)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(TextRenderer2D, nullptr);
        return mono_string_new(mono_domain_get(), _component->castRaw<TextRenderer2D>()->getText().c_str());
    }

    //////////////////////////////////////////
    inline void TextRenderer2DSetText(Component* _component, MonoString* _name)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(TextRenderer2D);

        Char* cstr = mono_string_to_utf8(_name);
        _component->castRaw<TextRenderer2D>()->setText(cstr);
        mono_free(cstr);
    }

    //////////////////////////////////////////
    inline void TextRenderer2DCalculateRequiredSizeForText(Component* _component, MonoString* _text, Vec2F& _outSize)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(TextRenderer2D);

        Char* cstr = mono_string_to_utf8(_text);
        _outSize = _component->castRaw<TextRenderer2D>()->calculateRequiredSizeForText(cstr);
        mono_free(cstr);
    }

    //////////////////////////////////////////
    inline void TextRenderer2DGetColor(Component* _component, U32& _outColor)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(TextRenderer2D);
        _outColor = _component->castRaw<TextRenderer2D>()->getColor().toRGBA_U8();
    }

    //////////////////////////////////////////
    inline void TextRenderer2DSetColor(Component* _component, U32 _color)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(TextRenderer2D);
        _component->castRaw<TextRenderer2D>()->setColor(ColorU32(_color));
    }


    //////////////////////////////////////////
    inline MonoString* SystemTooltip2DGetText(Component* _component)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(SystemTooltip2D, nullptr);
        return mono_string_new(mono_domain_get(), _component->castRaw<SystemTooltip2D>()->getText().c_str());
    }

    //////////////////////////////////////////
    inline void SystemTooltip2DSetText(Component* _component, MonoString* _text)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SystemTooltip2D);

        Char* textUtf8 = mono_string_to_utf8(_text);
        _component->castRaw<SystemTooltip2D>()->setText(textUtf8);
        mono_free(textUtf8);
    }

    //////////////////////////////////////////
    inline MonoString* EditBox2DGetText(Component* _component)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(EditBox2D, nullptr);
        return mono_string_new(mono_domain_get(), _component->castRaw<EditBox2D>()->getText().c_str());
    }

    //////////////////////////////////////////
    inline void EditBox2DSetText(Component* _component, MonoString* _text)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(EditBox2D);

        Char* cstr = mono_string_to_utf8(_text);
        _component->castRaw<EditBox2D>()->setText(cstr);
        mono_free(cstr);
    }

    //////////////////////////////////////////
    inline void EditBox2DGetSelected(Component* _component, bool& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(EditBox2D);
        _outValue = _component->castRaw<EditBox2D>()->getSelected();
    }

    //////////////////////////////////////////
    inline void EditBox2DSetSelected(Component* _component, bool _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(EditBox2D);
        _component->castRaw<EditBox2D>()->setSelected(_value);
    }

    //////////////////////////////////////////
    inline void EditBox2DSetTextRenderer(Component* _component, Component* _textRenderer)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(EditBox2D);

        if (_textRenderer)
        {
            MAZE_ERROR_RETURN_IF(
                !_textRenderer->getMetaClass()->isInheritedFrom<AbstractTextRenderer2D>(),
                "Component is not AbstractTextRenderer2D!");
            _component->castRaw<EditBox2D>()->setTextRenderer(_textRenderer->cast<AbstractTextRenderer2D>());
        }
        else
            _component->castRaw<EditBox2D>()->setTextRenderer(AbstractTextRenderer2DPtr());
    }

    //////////////////////////////////////////
    inline void EditBox2DGetCursorPosition(Component* _component, S32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(EditBox2D);
        _outValue = (S32)_component->castRaw<EditBox2D>()->getCursorPosition();
    }

    //////////////////////////////////////////
    inline void EditBox2DSetCursorPosition(Component* _component, S32 _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(EditBox2D);
        _component->castRaw<EditBox2D>()->setCursorPosition((Size)(_value > 0 ? _value : 0));
    }

    //////////////////////////////////////////
    inline void EditBox2DGetEventReceiverEid(Component* _component, S32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(EditBox2D);
        _outValue = (S32)_component->castRaw<EditBox2D>()->getEventReceiverEid();
    }

    //////////////////////////////////////////
    inline void EditBox2DSetEventReceiverEid(Component* _component, S32 _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(EditBox2D);
        _component->castRaw<EditBox2D>()->setEventReceiverEid(EntityId(_value));
    }

    //////////////////////////////////////////
    inline bool EditBox2DIsTextInputActive()
    {
        return EditBox2D::IsTextInputActive();
    }


    //////////////////////////////////////////
    inline void UITweenTransitionAlphaSetHidden(Component* _component, bool _value, bool _resetProgress)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionAlpha);
        _component->castRaw<UITweenTransitionAlpha>()->setHidden(_value, _resetProgress);
    }

    //////////////////////////////////////////
    inline void UITweenTransitionAlphaGetHidden(Component* _component, bool& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionAlpha);
        _outValue = _component->castRaw<UITweenTransitionAlpha>()->getHidden();
    }

    //////////////////////////////////////////
    inline void UITweenTransitionAlphaAddDelayTimer(Component* _component, F32 _time)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionAlpha);
        _component->castRaw<UITweenTransitionAlpha>()->addDelayTimer(_time);
    }

    //////////////////////////////////////////
    inline void UITweenTransitionAlphaSetDelayTimer(Component* _component, F32 _time)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionAlpha);
        _component->castRaw<UITweenTransitionAlpha>()->setDelayTimer(_time);
    }

    //////////////////////////////////////////
    inline void UITweenTransitionAlphaSetShowTime(Component* _component, F32 _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionAlpha);
        _component->castRaw<UITweenTransitionAlpha>()->setShowTime(_value);
    }

    //////////////////////////////////////////
    inline void UITweenTransitionAlphaGetShowTime(Component* _component, F32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionAlpha);
        _outValue = _component->castRaw<UITweenTransitionAlpha>()->getShowTime();
    }

    //////////////////////////////////////////
    inline void UITweenTransitionAlphaSetHideKoef(Component* _component, F32 _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionAlpha);
        _component->castRaw<UITweenTransitionAlpha>()->setHideKoef(_value);
    }

    //////////////////////////////////////////
    inline void UITweenTransitionAlphaGetHideKoef(Component* _component, F32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionAlpha);
        _outValue = _component->castRaw<UITweenTransitionAlpha>()->getHideKoef();
    }


    //////////////////////////////////////////
    inline void UITweenTransitionScaleSetHidden(Component* _component, bool _value, bool _resetProgress)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionScale);
        _component->castRaw<UITweenTransitionScale>()->setHidden(_value, _resetProgress);
    }

    //////////////////////////////////////////
    inline void UITweenTransitionScaleGetHidden(Component* _component, bool& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionScale);
        _outValue = _component->castRaw<UITweenTransitionScale>()->getHidden();
    }


    //////////////////////////////////////////
    inline void UITweenTransitionTranslationSetHidden(Component* _component, bool _value, bool _resetProgress)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionTranslation);
        _component->castRaw<UITweenTransitionTranslation>()->setHidden(_value, _resetProgress);
    }

    //////////////////////////////////////////
    inline void UITweenTransitionTranslationGetHidden(Component* _component, bool& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionTranslation);
        _outValue = _component->castRaw<UITweenTransitionTranslation>()->getHidden();
    }

    //////////////////////////////////////////
    inline void UITweenTransitionTranslationSetHiddenPosition(Component* _component, Vec2F const& _pos)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionTranslation);
        _component->castRaw<UITweenTransitionTranslation>()->setHiddenPosition(_pos);
    }

    //////////////////////////////////////////
    inline void UITweenTransitionTranslationGetHiddenPosition(Component* _component, Vec2F& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionTranslation);
        _outValue = _component->castRaw<UITweenTransitionTranslation>()->getHiddenPosition();
    }

    //////////////////////////////////////////
    inline void UITweenTransitionTranslationSetShownPosition(Component* _component, Vec2F const& _pos)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionTranslation);
        _component->castRaw<UITweenTransitionTranslation>()->setShownPosition(_pos);
    }

    //////////////////////////////////////////
    inline void UITweenTransitionTranslationGetShownPosition(Component* _component, Vec2F& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionTranslation);
        _outValue = _component->castRaw<UITweenTransitionTranslation>()->getShownPosition();
    }

    //////////////////////////////////////////
    inline void UITweenTransitionTranslationSetShowTime(Component* _component, F32 _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionTranslation);
        _component->castRaw<UITweenTransitionTranslation>()->setShowTime(_value);
    }

    //////////////////////////////////////////
    inline void UITweenTransitionTranslationGetShowTime(Component* _component, F32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionTranslation);
        _outValue = _component->castRaw<UITweenTransitionTranslation>()->getShowTime();
    }

    //////////////////////////////////////////
    inline void UITweenTransitionTranslationSetHideKoef(Component* _component, F32 _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionTranslation);
        _component->castRaw<UITweenTransitionTranslation>()->setHideKoef(_value);
    }

    //////////////////////////////////////////
    inline void UITweenTransitionTranslationGetHideKoef(Component* _component, F32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(UITweenTransitionTranslation);
        _outValue = _component->castRaw<UITweenTransitionTranslation>()->getHideKoef();
    }


    //////////////////////////////////////////
    inline bool SystemCursorIsValid(S32 _systemCursorId)
    {
        SystemCursor* systemCursor = SystemCursor::GetResourceFast(_systemCursorId);
        return !!systemCursor;
    }

    inline S32 SystemCursorGetOrLoad(MonoString* _name)
    {
        if (!SystemCursorManager::GetInstancePtr())
            return c_invalidResourceId;

        Char* cstr = mono_string_to_utf8(_name);
        S32 id = c_invalidResourceId;
        
        SystemCursorPtr const& systemCursor = SystemCursorManager::GetInstancePtr()->getOrLoadSystemCursor(cstr);
        if (systemCursor)
            id = systemCursor->getResourceId();

        mono_free(cstr);

        return id;
    }

    //////////////////////////////////////////
    inline void Layout2DAlignChildren(Component* _component) { _component->castRaw<Layout2D>()->alignChildren(); }

    //////////////////////////////////////////
    inline void Layout2DGetPaddingLeft(Component* _component, F32& _outValue) { _outValue = _component->castRaw<Layout2D>()->getPaddingLeft(); }

    //////////////////////////////////////////
    inline void Layout2DSetPaddingLeft(Component* _component, F32 _value) { _component->castRaw<Layout2D>()->setPaddingLeft(_value); }

    //////////////////////////////////////////
    inline void Layout2DGetPaddingRight(Component* _component, F32& _outValue) { _outValue = _component->castRaw<Layout2D>()->getPaddingRight(); }

    //////////////////////////////////////////
    inline void Layout2DSetPaddingRight(Component* _component, F32 _value) { _component->castRaw<Layout2D>()->setPaddingRight(_value); }

    //////////////////////////////////////////
    inline void Layout2DGetPaddingTop(Component* _component, F32& _outValue) { _outValue = _component->castRaw<Layout2D>()->getPaddingTop(); }

    //////////////////////////////////////////
    inline void Layout2DSetPaddingTop(Component* _component, F32 _value) { _component->castRaw<Layout2D>()->setPaddingTop(_value); }

    //////////////////////////////////////////
    inline void Layout2DGetPaddingBottom(Component* _component, F32& _outValue) { _outValue = _component->castRaw<Layout2D>()->getPaddingBottom(); }

    //////////////////////////////////////////
    inline void Layout2DSetPaddingBottom(Component* _component, F32 _value) { _component->castRaw<Layout2D>()->setPaddingBottom(_value); }

    //////////////////////////////////////////
    inline void Layout2DGetAutoWidth(Component* _component, bool& _outValue) { _outValue = _component->castRaw<Layout2D>()->getAutoWidth(); }

    //////////////////////////////////////////
    inline void Layout2DSetAutoWidth(Component* _component, bool _value) { _component->castRaw<Layout2D>()->setAutoWidth(_value); }

    //////////////////////////////////////////
    inline void Layout2DGetAutoHeight(Component* _component, bool& _outValue) { _outValue = _component->castRaw<Layout2D>()->getAutoHeight(); }

    //////////////////////////////////////////
    inline void Layout2DSetAutoHeight(Component* _component, bool _value) { _component->castRaw<Layout2D>()->setAutoHeight(_value); }


    //////////////////////////////////////////
    void MAZE_PLUGIN_CSHARP_API BindCppFunctionsUI()
    {
        // UIElement2D
        MAZE_UI_MONO_BIND_FUNC(UIElement2DSetFlags);
        MAZE_UI_MONO_BIND_FUNC(UIElement2DGetFlags);
        MAZE_UI_MONO_BIND_FUNC(UIElement2DSetFocused);
        MAZE_UI_MONO_BIND_FUNC(UIElement2DGetFocused);
        MAZE_UI_MONO_BIND_FUNC(UIElement2DSetPressed);
        MAZE_UI_MONO_BIND_FUNC(UIElement2DGetPressed);
        MAZE_UI_MONO_BIND_FUNC(UIElement2DTraceElement);
        MAZE_UI_MONO_BIND_FUNC(UIElement2DRefreshCursorFocus);

        // TextRenderer2D
        MAZE_UI_MONO_BIND_FUNC(TextRenderer2DGetText);
        MAZE_UI_MONO_BIND_FUNC(TextRenderer2DSetText);
        MAZE_UI_MONO_BIND_FUNC(TextRenderer2DCalculateRequiredSizeForText);
        MAZE_UI_MONO_BIND_FUNC(TextRenderer2DGetColor);
        MAZE_UI_MONO_BIND_FUNC(TextRenderer2DSetColor);

        // SystemTooltip2D
        MAZE_UI_MONO_BIND_FUNC(SystemTooltip2DGetText);
        MAZE_UI_MONO_BIND_FUNC(SystemTooltip2DSetText);

        // EditBox2D
        MAZE_UI_MONO_BIND_FUNC(EditBox2DGetText);
        MAZE_UI_MONO_BIND_FUNC(EditBox2DSetText);
        MAZE_UI_MONO_BIND_FUNC(EditBox2DGetSelected);
        MAZE_UI_MONO_BIND_FUNC(EditBox2DSetSelected);
        MAZE_UI_MONO_BIND_FUNC(EditBox2DSetTextRenderer);
        MAZE_UI_MONO_BIND_FUNC(EditBox2DGetCursorPosition);
        MAZE_UI_MONO_BIND_FUNC(EditBox2DSetCursorPosition);
        MAZE_UI_MONO_BIND_FUNC(EditBox2DGetEventReceiverEid);
        MAZE_UI_MONO_BIND_FUNC(EditBox2DSetEventReceiverEid);
        MAZE_UI_MONO_BIND_FUNC(EditBox2DIsTextInputActive);

        // UITweenTransitionAlpha
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionAlphaSetHidden);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionAlphaGetHidden);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionAlphaAddDelayTimer);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionAlphaSetDelayTimer);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionAlphaSetShowTime);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionAlphaGetShowTime);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionAlphaSetHideKoef);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionAlphaGetHideKoef);

        // UITweenTransitionScale
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionScaleSetHidden);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionScaleGetHidden);

        // UITweenTransitionTranslation
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionTranslationSetHidden);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionTranslationGetHidden);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionTranslationSetHiddenPosition);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionTranslationGetHiddenPosition);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionTranslationSetShownPosition);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionTranslationGetShownPosition);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionTranslationSetShowTime);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionTranslationGetShowTime);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionTranslationSetHideKoef);
        MAZE_UI_MONO_BIND_FUNC(UITweenTransitionTranslationGetHideKoef);

        // SystemCursor
        MAZE_UI_MONO_BIND_FUNC(SystemCursorIsValid);
        MAZE_UI_MONO_BIND_FUNC(SystemCursorGetOrLoad);

        // Layout2D
        MAZE_UI_MONO_BIND_FUNC(Layout2DAlignChildren);
        MAZE_UI_MONO_BIND_FUNC(Layout2DGetPaddingLeft);
        MAZE_UI_MONO_BIND_FUNC(Layout2DSetPaddingLeft);
        MAZE_UI_MONO_BIND_FUNC(Layout2DGetPaddingRight);
        MAZE_UI_MONO_BIND_FUNC(Layout2DSetPaddingRight);
        MAZE_UI_MONO_BIND_FUNC(Layout2DGetPaddingTop);
        MAZE_UI_MONO_BIND_FUNC(Layout2DSetPaddingTop);
        MAZE_UI_MONO_BIND_FUNC(Layout2DGetPaddingBottom);
        MAZE_UI_MONO_BIND_FUNC(Layout2DSetPaddingBottom);
		MAZE_UI_MONO_BIND_FUNC(Layout2DGetAutoWidth);
        MAZE_UI_MONO_BIND_FUNC(Layout2DSetAutoWidth);
        MAZE_UI_MONO_BIND_FUNC(Layout2DGetAutoHeight);
        MAZE_UI_MONO_BIND_FUNC(Layout2DSetAutoHeight);
    }

} // namespace Maze
//////////////////////////////////////////
