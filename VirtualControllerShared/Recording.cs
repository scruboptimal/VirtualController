using System.Text.Json;
using System.Text.Json.Serialization;
using VirtualControllerNative.Interop;

namespace VirtualControllerShared
{
    public class Recording
    {
        private int firstFrameIndex = 0;

        [JsonIgnore]
        public int FrameCount
        {
            get
            {
                return this.Frames.Count > 0 ?
                    this.Frames[this.Frames.Count - 1].FrameIndex + 1 : 0;
            }
        }

        public List<_GamepadState> Frames { get; set; } = new List<_GamepadState>();

        public void AddState(_GamepadState state)
        {
            if (this.Frames.Count == 0)
            {
                firstFrameIndex = state.FrameIndex;
            }

            // Offset all frames by the index of the first frame
            this.Frames.Add(new _GamepadState()
            {
                FrameIndex = state.FrameIndex - firstFrameIndex,
                State = state.State
            });
        }
    }
}
