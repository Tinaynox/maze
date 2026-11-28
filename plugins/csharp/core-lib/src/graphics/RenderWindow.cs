using Maze.Core;

namespace Maze.Graphics
{
    public class RenderWindow : RenderTarget
    {
        public RenderWindow(int resourceId = -1)
            : base(resourceId)
        {
        }

        public bool Focused => m_ResourceId != -1 && InternalCalls.RenderWindowGetFocused(m_ResourceId);

        public static RenderWindow Create(Vec2U windowSize, string title)
        {
            return Create(windowSize, title, false, new Vec2U(0, 0));
        }

        public static RenderWindow CreateResizable(Vec2U windowSize, string title, Vec2U minSize)
        {
            return Create(windowSize, title, true, minSize);
        }

        public static RenderWindow Create(Vec2U windowSize, string title, bool resizable, Vec2U minSize)
        {
            int resourceId = InternalCalls.CreateRenderWindow(ref windowSize, title, resizable, ref minSize);
            RenderWindow renderWindow = new RenderWindow(resourceId);
            renderWindow.m_OwnsResourceId = true;
            return renderWindow;
        }

        public override void ReleaseResource()
        {
            if (m_OwnsResourceId && m_ResourceId != -1)
            {
                InternalCalls.DestroyRenderWindow(m_ResourceId);
                m_ResourceId = -1;
                m_OwnsResourceId = false;
            }
        }

    }
}
