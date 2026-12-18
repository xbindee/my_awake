// Tray menu.
// (C) 2026 Salvatore Meschini. MIT License.
#include "app/tray_menu.h"

#include "core/i18n.h"
#include "ui/controls.h"
#include "ui/theme.h"
#include "util/handles.h"

namespace traymenu {

namespace {

enum : UINT {
    kCmdActive = 100,
    kCmdSettings,
    kCmdExit,
    kCmdScreenOff,
};

// Menu icons (Segoe Fluent Icons / MDL2 Assets code points).
constexpr wchar_t kIconActive = 0xEC32;     // coffee cup: stay awake
constexpr wchar_t kIconScreenOff = 0xE7F4;  // monitor
constexpr wchar_t kIconSettings = 0xE713;   // gear
constexpr wchar_t kIconExit = 0xE711;       // cross

// The bitmaps of one menu. The menu does not own item bitmaps, so they live until TrackPopupMenuEx has returned.
class MenuIcons {
public:
    explicit MenuIcons(UINT dpi) : dpi_(dpi) {}
    // A checked item's icon sits on a highlight: Windows draws no check mark next to an item bitmap.
    HBITMAP Get(wchar_t glyph, bool checked = false) {
        if (count_ >= kMax) return nullptr;
        bitmaps_[count_].Reset(ui::CreateMenuIcon(glyph, dpi_, checked));
        return bitmaps_[count_++].Get();
    }

private:
    static constexpr int kMax = 8;
    UINT dpi_;
    UniqueBitmap bitmaps_[kMax];
    int count_ = 0;
};

void AppendItem(HMENU menu, UINT id, const wchar_t* text, bool checked, bool radio, HBITMAP icon = nullptr) {
    MENUITEMINFOW mii{};
    mii.cbSize = sizeof(mii);
    mii.fMask = MIIM_FTYPE | MIIM_STATE | MIIM_ID | MIIM_STRING;
    if (icon) {
        mii.fMask |= MIIM_BITMAP;
        mii.hbmpItem = icon;
    }
    mii.fType = MFT_STRING | (radio ? MFT_RADIOCHECK : 0u);
    mii.fState = checked ? MFS_CHECKED : MFS_UNCHECKED;
    mii.wID = id;
    mii.dwTypeData = const_cast<wchar_t*>(text);
    ::InsertMenuItemW(menu, static_cast<UINT>(::GetMenuItemCount(menu)), TRUE, &mii);
}

void AppendSeparator(HMENU menu) {
    MENUITEMINFOW mii{};
    mii.cbSize = sizeof(mii);
    mii.fMask = MIIM_FTYPE;
    mii.fType = MFT_SEPARATOR;
    ::InsertMenuItemW(menu, static_cast<UINT>(::GetMenuItemCount(menu)), TRUE, &mii);
}

}  // namespace

Choice Show(HWND owner, POINT pt, const Status& st, bool screenOff) {
    Choice choice;
    UniqueMenu menu(::CreatePopupMenu());
    if (!menu) return choice;
    MenuIcons icons(::GetDpiForWindow(owner));

    const bool active = st.mode == Mode::Active;
    AppendItem(menu.Get(), kCmdActive, i18n::Tr(S::MenuActive), active, true, icons.Get(kIconActive, active));

    AppendSeparator(menu.Get());
    if (screenOff)
        AppendItem(menu.Get(), kCmdScreenOff, i18n::Tr(S::MenuScreenOff), false, false, icons.Get(kIconScreenOff));
    AppendItem(menu.Get(), kCmdSettings, i18n::Tr(S::MenuSettings), false, false, icons.Get(kIconSettings));
    AppendItem(menu.Get(), kCmdExit, i18n::Tr(S::MenuExit), false, false, icons.Get(kIconExit));

    theme::ApplyMenus();
    UINT flags = TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY;
    flags |= ::GetSystemMetrics(SM_MENUDROPALIGNMENT) ? TPM_RIGHTALIGN : TPM_LEFTALIGN;
    // The standard tray-menu fix: foreground first, WM_NULL afterwards, so the menu closes on outside clicks.
    ::SetForegroundWindow(owner);
    const UINT cmd = static_cast<UINT>(::TrackPopupMenuEx(menu.Get(), flags, pt.x, pt.y, owner, nullptr));
    ::PostMessageW(owner, WM_NULL, 0, 0);

    using K = Choice::Kind;
    if (cmd == kCmdActive) choice.kind = K::Active;
    else if (cmd == kCmdScreenOff) choice.kind = K::ScreenOff;
    else if (cmd == kCmdSettings) choice.kind = K::Settings;
    else if (cmd == kCmdExit) choice.kind = K::Exit;
    return choice;
}

}  // namespace traymenu
