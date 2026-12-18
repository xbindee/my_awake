// The pages of the Settings window.
// (C) 2026 Salvatore Meschini. MIT License.
#pragma once

#include "ui/settings/page.h"

// General: theme, start with Windows, show all notification area icons.
class GeneralPage : public Page {
public:
    GeneralPage(SettingsDraft& d, const ui::Fonts& f) : Page(d, f, S::SetGeneral) {}
    void Load() override;
    bool Store(HWND& invalid) override;

private:
    bool Build() override;
    void DoLayout(ui::Stack& s, int height) override;
    void OnCommand(int id, int code, HWND ctl) override;
    void UpdateAutostartHint();
    void ShowAllTrayIcons();

    HWND lblTheme_ = nullptr, descTheme_ = nullptr, cmbTheme_ = nullptr;
    HWND lblAuto_ = nullptr, descAuto_ = nullptr, hintAuto_ = nullptr, chkAuto_ = nullptr;
    // Windows 11 22H2 and later only: the row is hidden elsewhere.
    bool iconsSupported_ = false;
    HWND lblIcons_ = nullptr, descIcons_ = nullptr, msgIcons_ = nullptr, btnIcons_ = nullptr;
};

// How to keep the PC awake: method, key, full key press, idle time.
class KeepAwakePage : public Page {
public:
    KeepAwakePage(SettingsDraft& d, const ui::Fonts& f) : Page(d, f, S::SetMethod) {}
    void Load() override;
    bool Store(HWND& invalid) override;

private:
    bool Build() override;
    void DoLayout(ui::Stack& s, int height) override;
    void OnCommand(int id, int code, HWND ctl) override;
    void UpdateEnabling();

    bool customInvalid_ = false, idleInvalid_ = false;
    HWND rdoInput_ = nullptr, rdoPower_ = nullptr, rdoSystem_ = nullptr, rdoBoth_ = nullptr;
    HWND lblKey_ = nullptr, descKey_ = nullptr, cmbKey_ = nullptr;
    HWND lblCustom_ = nullptr, descCustom_ = nullptr, edtCustom_ = nullptr;
    HWND lblFull_ = nullptr, descFull_ = nullptr, chkFull_ = nullptr;
    HWND lblIdle_ = nullptr, descIdle_ = nullptr, edtIdle_ = nullptr, spnIdle_ = nullptr;
};

// When to pause: locked session, battery.
class PausePage : public Page {
public:
    PausePage(SettingsDraft& d, const ui::Fonts& f) : Page(d, f, S::SetPause) {}
    void Load() override;
    bool Store(HWND& invalid) override;

private:
    bool Build() override;
    void DoLayout(ui::Stack& s, int height) override;

    HWND lblLocked_ = nullptr, descLocked_ = nullptr, chkLocked_ = nullptr;
    HWND lblAc_ = nullptr, descAc_ = nullptr, chkAc_ = nullptr;
};
