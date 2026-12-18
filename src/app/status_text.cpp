// Status text.
// (C) 2026 Salvatore Meschini. MIT License.
#include "app/status_text.h"

#include "core/i18n.h"
#include "util/wstr.h"

namespace status {

void Tooltip(const Status& s, wchar_t* out, size_t cap) {
    const wchar_t* text = i18n::Tr(S::TipOff);
    if (s.effective.pause == PauseReason::Locked) text = i18n::Tr(S::TipPausedLocked);
    else if (s.effective.pause == PauseReason::Battery) text = i18n::Tr(S::TipPausedBattery);
    else if (s.mode == Mode::Active) text = i18n::Tr(S::TipActive);
    CopyStr(out, cap, text);
}

}  // namespace status
