using Maze.Core;
using System;
using System.Runtime.CompilerServices;

namespace Maze.UI
{
    public static class InternalCalls
    {
        #region UIElement2D
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UIElement2DSetFlags(NativePtr nativeComponentPtr, int flags);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UIElement2DGetFlags(NativePtr nativeComponentPtr, out int outFlags);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UIElement2DSetFocused(NativePtr nativeComponentPtr, bool value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UIElement2DGetFocused(NativePtr nativeComponentPtr, out bool outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UIElement2DSetPressed(NativePtr nativeComponentPtr, bool value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UIElement2DGetPressed(NativePtr nativeComponentPtr, out bool outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool UIElement2DTraceElement(NativePtr nativeComponentPtr, ref Vec2F renderTargetCoords, int[] ignoreEntityIds);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UIElement2DRefreshCursorFocus(NativePtr nativeComponentPtr);
        #endregion

        #region TextRenderer2D
        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static string TextRenderer2DGetText(NativePtr nativeComponentPtr);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void TextRenderer2DSetText(NativePtr nativeComponentPtr, string text);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void TextRenderer2DCalculateRequiredSizeForText(NativePtr nativeComponentPtr, string text, out Vec2F outSize);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void TextRenderer2DGetColor(NativePtr nativeComponentPtr, out uint outColor);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void TextRenderer2DSetColor(NativePtr nativeComponentPtr, uint color);
        #endregion

        #region SystemTooltip2D
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static string SystemTooltip2DGetText(NativePtr nativeComponentPtr);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SystemTooltip2DSetText(NativePtr nativeComponentPtr, string text);
        #endregion

        #region EditBox2D
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static string EditBox2DGetText(NativePtr nativeComponentPtr);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void EditBox2DSetText(NativePtr nativeComponentPtr, string text);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void EditBox2DGetSelected(NativePtr nativeComponentPtr, out bool outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void EditBox2DSetSelected(NativePtr nativeComponentPtr, bool value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void EditBox2DSetTextRenderer(NativePtr nativeComponentPtr, NativePtr textRendererComponentPtr);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void EditBox2DGetCursorPosition(NativePtr nativeComponentPtr, out int outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void EditBox2DSetCursorPosition(NativePtr nativeComponentPtr, int value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void EditBox2DGetEventReceiverEid(NativePtr nativeComponentPtr, out int outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void EditBox2DSetEventReceiverEid(NativePtr nativeComponentPtr, int value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool EditBox2DIsTextInputActive();
        #endregion

        #region UITweenTransitionAlpha
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionAlphaSetHidden(NativePtr nativeComponentPtr, bool value, bool resetProgress = false);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionAlphaGetHidden(NativePtr nativeComponentPtr, out bool outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionAlphaAddDelayTimer(NativePtr nativeComponentPtr, float value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionAlphaSetDelayTimer(NativePtr nativeComponentPtr, float value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionAlphaSetShowTime(NativePtr nativeComponentPtr, float value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionAlphaGetShowTime(NativePtr nativeComponentPtr, out float outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionAlphaSetHideKoef(NativePtr nativeComponentPtr, float value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionAlphaGetHideKoef(NativePtr nativeComponentPtr, out float outValue);
        #endregion

        #region UITweenTransitionScale
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionScaleSetHidden(NativePtr nativeComponentPtr, bool value, bool resetProgress = false);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionScaleGetHidden(NativePtr nativeComponentPtr, out bool outValue);
        #endregion

        #region UITweenTransitionTranslation
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionTranslationSetHidden(NativePtr nativeComponentPtr, bool value, bool resetProgress = false);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionTranslationGetHidden(NativePtr nativeComponentPtr, out bool outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionTranslationSetShowTime(NativePtr nativeComponentPtr, float value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionTranslationGetShowTime(NativePtr nativeComponentPtr, out float outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionTranslationSetHideKoef(NativePtr nativeComponentPtr, float value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionTranslationGetHideKoef(NativePtr nativeComponentPtr, out float outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionTranslationSetHiddenPosition(NativePtr nativeComponentPtr, ref Vec2F value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionTranslationGetHiddenPosition(NativePtr nativeComponentPtr, out Vec2F outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionTranslationSetShownPosition(NativePtr nativeComponentPtr, ref Vec2F value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void UITweenTransitionTranslationGetShownPosition(NativePtr nativeComponentPtr, out Vec2F outValue);
        #endregion

        #region SystemCursor
        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool SystemCursorIsValid(int systemCursorId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int SystemCursorGetOrLoad(string systemCursorName);
        #endregion

        #region Layout2D
        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool Layout2DAlignChildren(NativePtr nativeComponentPtr);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool Layout2DGetPaddingLeft(NativePtr nativeComponentPtr, out float _outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool Layout2DSetPaddingLeft(NativePtr nativeComponentPtr, float _value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool Layout2DGetPaddingRight(NativePtr nativeComponentPtr, out float _outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool Layout2DSetPaddingRight(NativePtr nativeComponentPtr, float _value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool Layout2DGetPaddingTop(NativePtr nativeComponentPtr, out float _outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool Layout2DSetPaddingTop(NativePtr nativeComponentPtr, float _value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool Layout2DGetPaddingBottom(NativePtr nativeComponentPtr, out float _outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool Layout2DSetPaddingBottom(NativePtr nativeComponentPtr, float _value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool Layout2DGetAutoWidth(NativePtr nativeComponentPtr, out bool _outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool Layout2DSetAutoWidth(NativePtr nativeComponentPtr, bool _value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool Layout2DGetAutoHeight(NativePtr nativeComponentPtr, out bool _outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool Layout2DSetAutoHeight(NativePtr nativeComponentPtr, bool _value);
        #endregion
    }
}
