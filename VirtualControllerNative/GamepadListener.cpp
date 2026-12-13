#include "pch.h"
#include "GamepadListener_h.h"
#include "GamepadListener.h"

#include <Xinput.h>

namespace VirtualControllerNative
{
    // Button mask mapping
    const std::unordered_map<GamepadButton, int32_t> ButtonMap = {
        { GamepadButton::DPadUp,         XINPUT_GAMEPAD_DPAD_UP },
        { GamepadButton::DPadDown,       XINPUT_GAMEPAD_DPAD_DOWN },
        { GamepadButton::DPadLeft,       XINPUT_GAMEPAD_DPAD_LEFT },
        { GamepadButton::DPadRight,      XINPUT_GAMEPAD_DPAD_RIGHT },
        { GamepadButton::Start,          XINPUT_GAMEPAD_START },
        { GamepadButton::Back,           XINPUT_GAMEPAD_BACK },
        { GamepadButton::LeftShoulder,   XINPUT_GAMEPAD_LEFT_SHOULDER },
        { GamepadButton::RightShoulder,  XINPUT_GAMEPAD_RIGHT_SHOULDER },
        { GamepadButton::LeftThumb,      XINPUT_GAMEPAD_LEFT_THUMB },
        { GamepadButton::RightThumb,     XINPUT_GAMEPAD_RIGHT_THUMB },
        { GamepadButton::A,              XINPUT_GAMEPAD_A },
        { GamepadButton::B,              XINPUT_GAMEPAD_B },
        { GamepadButton::X,              XINPUT_GAMEPAD_X },
        { GamepadButton::Y,              XINPUT_GAMEPAD_Y }
    };

    static int frameIdx = 0;
    HRESULT GamepadListener::StartListening(IGamepadEventHandler* handler, int controllerIndex)
    {
        if (!handler) { return E_POINTER; }
        if (m_running) { return S_OK; }

        m_frameIndex = 0;
        m_running = true;
        m_thread = std::thread(
            [this, controllerIndex, handler]()
            {
                XINPUT_STATE prevState = {};
                while (m_running)
                {
                    XINPUT_STATE state = {};
                    if (XInputGetState(controllerIndex, &state) == ERROR_SUCCESS)
                    {
                        const bool anyChange = (state.Gamepad.wButtons != prevState.Gamepad.wButtons) ||
                            (state.Gamepad.bLeftTrigger != prevState.Gamepad.bLeftTrigger) ||
                            (state.Gamepad.bRightTrigger != prevState.Gamepad.bRightTrigger);

                        GamepadButton result = GamepadButton::None;
                        for (const auto& pair : ButtonMap)
                        {
                            const GamepadButton button = pair.first;
                            const DWORD mask = pair.second;

                            if (state.Gamepad.wButtons & mask)
                            {
                                result = (GamepadButton)(result | button);
                            }
                        }

                        if (state.Gamepad.bLeftTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD)
                        {
                            result = (GamepadButton)(result | GamepadButton::LeftTrigger);
                        }

                        if (state.Gamepad.bRightTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD)
                        {
                            result = (GamepadButton)(result | GamepadButton::RightTrigger);
                        }

                        if (anyChange)
                        {
                            const GamepadState state = { result, m_frameIndex };
                            (void)handler->HandleGamepadState(state);
                        }
                        prevState = state;
                    }

                    m_frameIndex++;
                    Sleep(FRAME_TIME_MS); // Polling interval
                }
            });

        return S_OK;
    }

    HRESULT GamepadListener::StartPlayback(int numStates, GamepadState stateData[], IGamepadEventHandler* handler)
    {
        if (m_running) { return S_OK; }

        m_frameIndex = 0;
        m_running = true;
        m_thread = std::thread(
            [this, numStates, stateData, handler]()
            {
                int nextStateIdx = 0;
                while (m_running && nextStateIdx < numStates)
                {
                    const auto state = stateData[nextStateIdx];
                    if (stateData[nextStateIdx].FrameIndex == m_frameIndex)
                    {
                        (void)handler->HandleGamepadState(state);
                        nextStateIdx++;
                    }

                    m_frameIndex++;
                    Sleep(FRAME_TIME_MS); // Polling interval
                }
            });

        return S_OK;
    }

    HRESULT GamepadListener::Stop()
    {
        if (!m_running)
        {
            return S_OK;
        }

        m_running = false;

        if (m_thread.joinable())
        {
            m_thread.join();
        }

        return S_OK;
    }
}

EXTERN_C
__declspec(dllexport)
HRESULT CreateGamepadListener(IGamepadListener** listener)
{
    Microsoft::WRL::ComPtr<VirtualControllerNative::GamepadListener> tmpListener;
    RETURN_IF_FAILED(MakeAndInitialize<VirtualControllerNative::GamepadListener>(&tmpListener));

    *listener = tmpListener.Detach();
    return S_OK;
}
