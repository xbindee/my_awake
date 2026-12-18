// Mode state machine and effective-state evaluation. Pure logic, unit-tested.
// (C) 2026 Salvatore Meschini. MIT License.
#pragma once

#include <cstdint>

enum class Mode : uint8_t { Off, Active };

enum class Led : uint8_t { Green, Amber, Red };

enum class PauseReason : uint8_t { None, Locked, Battery };

class ModeMachine {
public:
    Mode Current() const { return mode_; }

    // Startup: restore the saved mode. Anything other than Off becomes Active.
    void Restore(Mode persistent);

    // Menu action. Returns true when the state changed.
    bool ClickActive();

private:
    Mode mode_ = Mode::Active;
};

struct EffectiveInput {
    Mode mode = Mode::Off;
    bool pauseWhenLocked = false;
    bool locked = false;
    bool onlyOnAc = false;
    bool onBattery = false;
};

struct Effective {
    bool keepAwake = false;
    Led led = Led::Red;
    PauseReason pause = PauseReason::None;
};

bool ModeWantsAwake(Mode mode);
Effective Evaluate(const EffectiveInput& in);
