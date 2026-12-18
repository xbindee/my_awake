// Mode state machine tests.
// (C) 2026 Salvatore Meschini. MIT License.
#include "test.h"

#include "core/mode.h"

TEST(mode_unchecking_goes_off) {
    ModeMachine m;
    m.Restore(Mode::Active);
    m.ClickActive();
    CHECK(m.Current() == Mode::Off);
    m.ClickActive();
    CHECK(m.Current() == Mode::Active);
}

TEST(mode_restore) {
    ModeMachine m;
    m.Restore(Mode::Off);
    CHECK(m.Current() == Mode::Off);
    m.Restore(Mode::Active);
    CHECK(m.Current() == Mode::Active);
}

TEST(mode_effective_state) {
    EffectiveInput in;
    in.mode = Mode::Active;
    Effective e = Evaluate(in);
    CHECK(e.keepAwake && e.led == Led::Green && e.pause == PauseReason::None);

    in.mode = Mode::Off;
    CHECK(!Evaluate(in).keepAwake);
    CHECK(Evaluate(in).led == Led::Red);
}

TEST(mode_effective_conditions) {
    EffectiveInput in;
    in.mode = Mode::Active;
    in.locked = true;
    CHECK(Evaluate(in).keepAwake);  // locked, but pausing is off
    in.pauseWhenLocked = true;
    Effective e = Evaluate(in);
    CHECK(!e.keepAwake && e.led == Led::Green && e.pause == PauseReason::Locked);
    in.locked = false;
    in.onBattery = true;
    CHECK(Evaluate(in).keepAwake);  // on battery, but "only on AC" is off
    in.onlyOnAc = true;
    e = Evaluate(in);
    CHECK(!e.keepAwake && e.pause == PauseReason::Battery);
    in.onBattery = false;
    CHECK(Evaluate(in).keepAwake);
    in.mode = Mode::Off;
    in.onBattery = true;
    CHECK(Evaluate(in).pause == PauseReason::None);  // nothing to pause
}
