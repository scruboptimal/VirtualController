using System.Runtime.InteropServices;
using VirtualControllerNative.Interop;

namespace VirtualControllerShared
{
    public delegate void GamepadEventHandler(_GamepadState state);

    public class GamepadListener : IGamepadEventHandler
    {
        private IGamepadListener m_listener;
        private int m_index;

        public event GamepadEventHandler? OnGamepadEvent;

        public GamepadListener(int index)
        {
            m_index = index;
            NativeMethods.CreateGamepadListener(out m_listener);
        }

        public void StartListening()
        {
            m_listener.StartListening(this, m_index);
        }
        
        public void StartPlayback(_GamepadState[] recording)
        {
            m_listener.StartPlayback(recording.Length, ref recording[0], this);
        }

        public void Stop()
        {
            m_listener.Stop();
        }

        public void HandleGamepadState(_GamepadState state)
        {
            OnGamepadEvent?.Invoke(state);
        }

        static class NativeMethods
        {
            [DllImport("VirtualControllerNative.dll")]
            public static extern void CreateGamepadListener(out IGamepadListener listener);
        }
    }
}
