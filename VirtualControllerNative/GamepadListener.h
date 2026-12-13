#pragma once

namespace VirtualControllerNative
{
    class GamepadListener : public RuntimeClass<RuntimeClassFlags<ClassicCom>, 
        IGamepadListener>
    {
        const int FRAME_TIME_MS = 16;

    public:
        GamepadListener() = default;
        virtual HRESULT StartListening(IGamepadEventHandler* handler, int controllerIndex) override;
        virtual HRESULT StartPlayback(int numStates, GamepadState stateData[], IGamepadEventHandler* handler) override;
        virtual HRESULT Stop() override;

    private:

        int m_frameIndex = 0;
        bool m_running = false;
        std::thread m_thread;
    };
}