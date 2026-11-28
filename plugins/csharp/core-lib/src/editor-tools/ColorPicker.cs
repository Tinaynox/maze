using Maze.Graphics;

namespace Maze.EditorTools
{
    public class ColorPickerSession
    {
        readonly int m_SessionId;
        uint m_LastVersion = 0u;

        internal ColorPickerSession(int sessionId)
        {
            m_SessionId = sessionId;
        }

        public bool Active => m_SessionId != 0 && InternalCalls.ColorPickerIsSessionActive(m_SessionId);

        public bool TryGetChangedColor(out ColorU32 color)
        {
            color = new ColorU32(0u);
            if (!InternalCalls.ColorPickerGetSessionColor(m_SessionId, out uint colorValue, out uint version))
                return false;

            if (version == m_LastVersion)
                return false;

            m_LastVersion = version;
            color = new ColorU32(colorValue);
            return true;
        }
    }

    public static class ColorPicker
    {
        public static ColorPickerSession Open(ColorU32 color)
        {
            int sessionId = InternalCalls.ColorPickerOpen(color.ToUInt());
            return sessionId != 0 ? new ColorPickerSession(sessionId) : null;
        }
    }
}
