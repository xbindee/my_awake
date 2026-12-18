// Human-readable status: the tray tooltip.
// (C) 2026 Salvatore Meschini. MIT License.
#pragma once

#include "util/win.h"
#include "core/mode.h"

// A snapshot of what Awake is doing, taken by App::Evaluate.
struct Status {
    Mode mode = Mode::Active;
    Effective effective{};
};

namespace status {

// The tray tooltip.
void Tooltip(const Status& s, wchar_t* out, size_t cap);

}  // namespace status
