// Mode state machine.
// (C) 2026 Salvatore Meschini. MIT License.
#include "core/mode.h"

void ModeMachine::Restore(Mode persistent) { mode_ = persistent == Mode::Off ? Mode::Off : Mode::Active; }

bool ModeMachine::ClickActive() {
    mode_ = mode_ == Mode::Active ? Mode::Off : Mode::Active;
    return true;
}

bool ModeWantsAwake(Mode mode) { return mode == Mode::Active; }

Effective Evaluate(const EffectiveInput& in) {
    Effective out;
    const bool wants = ModeWantsAwake(in.mode);
    const bool pausedLocked = in.pauseWhenLocked && in.locked;
    const bool pausedBattery = in.onlyOnAc && in.onBattery;
    out.keepAwake = wants && !pausedLocked && !pausedBattery;
    if (wants && pausedLocked) out.pause = PauseReason::Locked;
    else if (wants && pausedBattery) out.pause = PauseReason::Battery;
    // The tray shows the coffee cup while Awake is on, and the red ball only after it is turned off.
    out.led = in.mode == Mode::Off ? Led::Red : Led::Green;
    return out;
}
