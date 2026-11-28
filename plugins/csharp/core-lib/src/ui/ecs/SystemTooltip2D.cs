using Maze.Core;

namespace Maze.UI
{
    public class SystemTooltip2D : NativeComponent
    {
        public string Text
        {
            get => InternalCalls.SystemTooltip2DGetText(NativeComponentPtr);
            set => InternalCalls.SystemTooltip2DSetText(NativeComponentPtr, value ?? "");
        }

        public SystemTooltip2D(NativePtr nativeComponentPtr)
            : base(nativeComponentPtr)
        {
        }
    }
}
