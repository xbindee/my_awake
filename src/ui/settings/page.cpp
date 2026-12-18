// Settings page base.
// (C) 2026 Salvatore Meschini. MIT License.
#include "ui/settings/page.h"

#include "ui/controls.h"
#include "ui/theme.h"

#include <commctrl.h>
#include <windowsx.h>

namespace {
constexpr const wchar_t* kPageClass = L"Awake.SettingsPage";
}

Page::~Page() {
    if (hwnd_) ::DestroyWindow(hwnd_);
}

bool Page::Create(HWND parent) {
    HINSTANCE inst = ::GetModuleHandleW(nullptr);
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    if (!::GetClassInfoExW(inst, kPageClass, &wc)) {
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = &Page::Proc;
        wc.hInstance = inst;
        wc.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = kPageClass;
        if (!::RegisterClassExW(&wc)) return false;
    }
    // Hidden until selected; WS_EX_CONTROLPARENT lets the dialog manager walk into the page's controls.
    if (!::CreateWindowExW(WS_EX_CONTROLPARENT, kPageClass, L"", WS_CHILD | WS_CLIPCHILDREN | WS_VSCROLL, 0, 0, 10, 10,
                           parent, nullptr, inst, this))
        return false;
    ::ShowScrollBar(hwnd_, SB_VERT, FALSE);
    // WS_GROUP: the arrow keys of the navigation tabs stop here instead of walking into the page.
    title_ = Add(L"STATIC", i18n::Tr(titleId_), SS_LEFT | SS_NOPREFIX | WS_GROUP, ui::kIdHeaderFirst);
    tip_ = ui::CreateTooltip(hwnd_);
    if (!Build()) return false;
    OnFontsChanged();
    ApplyTheme();
    return true;
}

LRESULT CALLBACK Page::Proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    Page* self = nullptr;
    if (msg == WM_NCCREATE) {
        self = static_cast<Page*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        self->hwnd_ = hwnd;
        ::SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    } else {
        self = reinterpret_cast<Page*>(::GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    }
    if (!self) return ::DefWindowProcW(hwnd, msg, wp, lp);
    const LRESULT r = self->OnMessage(msg, wp, lp);
    if (msg == WM_NCDESTROY) {
        ::SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        self->hwnd_ = nullptr;
        self->tip_ = nullptr;  // owned by the page window, destroyed with it
    }
    return r;
}

LRESULT Page::OnMessage(UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_COMMAND: {
        const int code = HIWORD(wp);
        HWND ctl = reinterpret_cast<HWND>(lp);
        if (code == EN_SETFOCUS || code == CBN_SETFOCUS || code == BN_SETFOCUS) ScrollIntoView(ctl);
        OnCommand(LOWORD(wp), code, ctl);
        return 0;
    }
    case WM_VSCROLL: {
        const int step = S_(32);
        int next = scrollY_;
        switch (LOWORD(wp)) {
        case SB_LINEUP: next -= step; break;
        case SB_LINEDOWN: next += step; break;
        case SB_PAGEUP: next -= lastHeight_; break;
        case SB_PAGEDOWN: next += lastHeight_; break;
        case SB_TOP: next = 0; break;
        case SB_BOTTOM: next = MaxScroll(); break;
        case SB_THUMBTRACK:
        case SB_THUMBPOSITION: {
            SCROLLINFO si{};
            si.cbSize = sizeof(si);
            si.fMask = SIF_TRACKPOS;
            ::GetScrollInfo(hwnd_, SB_VERT, &si);
            next = si.nTrackPos;
            break;
        }
        default: return 0;
        }
        SetScroll(next);
        return 0;
    }
    case WM_MOUSEWHEEL:
        OnWheel(GET_WHEEL_DELTA_WPARAM(wp));
        return 0;
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN: {
        HDC dc = reinterpret_cast<HDC>(wp);
        HWND ctl = reinterpret_cast<HWND>(lp);
        if (HBRUSH custom = OnCtlColor(dc, ctl)) return reinterpret_cast<LRESULT>(custom);
        return reinterpret_cast<LRESULT>(ui::CtlColorStatic(dc, ctl));
    }
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX: return reinterpret_cast<LRESULT>(ui::CtlColorEdit(reinterpret_cast<HDC>(wp)));
    case WM_ERASEBKGND: return 1;
    case WM_DESTROY: OnDestroy(); return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = ::BeginPaint(hwnd_, &ps);
        RECT rc;
        ::GetClientRect(hwnd_, &rc);
        ui::PaintBackground(dc, rc, cards_, cardCount_, Dpi());
        ::EndPaint(hwnd_, &ps);
        return 0;
    }
    default: break;
    }
    return ::DefWindowProcW(hwnd_, msg, wp, lp);
}

int Page::Layout(int width, int height) {
    lastWidth_ = width;
    lastHeight_ = height;
    const bool measureOnly = height <= 0;
    if (!measureOnly && hwnd_) {
        RECT rc{};
        ::GetClientRect(hwnd_, &rc);
        if (rc.right > 0 && rc.bottom > 0) {
            width = rc.right;
            height = rc.bottom;
            lastWidth_ = width;
            lastHeight_ = height;
        }
    }

    auto layoutAt = [&](int w) {
        appliedScroll_ = 0;
        const int margin = S_(24);
        ui::Stack s(fonts_.normal.Get(), Dpi(), margin, w - 2 * margin, S_(16));
        s.Text(title_, fonts_.title.Get(), 14);
        DoLayout(s, height);
        cardCount_ = s.CardCount();
        for (int i = 0; i < cardCount_; ++i) cards_[i] = s.Cards()[i];
        contentH_ = s.Y() + ReserveHeight() + S_(8);
    };

    layoutAt(width);
    if (measureOnly) {
        scrollY_ = 0;
        appliedScroll_ = 0;
        if (hwnd_) ::ShowScrollBar(hwnd_, SB_VERT, FALSE);
    } else {
        const bool need = contentH_ > height;
        ::ShowScrollBar(hwnd_, SB_VERT, need);
        RECT rc{};
        ::GetClientRect(hwnd_, &rc);
        if (rc.right > 0 && rc.right != width) {
            width = rc.right;
            lastWidth_ = width;
            layoutAt(width);
            ::ShowScrollBar(hwnd_, SB_VERT, contentH_ > height);
        }
        if (scrollY_ > MaxScroll()) scrollY_ = MaxScroll();
        if (scrollY_ < 0) scrollY_ = 0;
        UpdateScrollBar();
        ApplyScroll();
    }
    ::InvalidateRect(hwnd_, nullptr, TRUE);
    return contentH_;
}

int Page::MaxScroll() const {
    const int extra = contentH_ - lastHeight_;
    return extra > 0 ? extra : 0;
}

void Page::UpdateScrollBar() {
    if (!hwnd_) return;
    SCROLLINFO si{};
    si.cbSize = sizeof(si);
    si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    si.nMin = 0;
    si.nMax = contentH_ > 0 ? contentH_ - 1 : 0;
    si.nPage = lastHeight_ > 0 ? static_cast<UINT>(lastHeight_) : 0;
    si.nPos = scrollY_;
    ::SetScrollInfo(hwnd_, SB_VERT, &si, TRUE);
}

void Page::ApplyScroll() {
    if (!hwnd_ || scrollY_ == appliedScroll_) return;
    const int dy = scrollY_ - appliedScroll_;
    for (HWND c = ::GetWindow(hwnd_, GW_CHILD); c; c = ::GetWindow(c, GW_HWNDNEXT)) {
        RECT r{};
        ::GetWindowRect(c, &r);
        ::MapWindowPoints(nullptr, hwnd_, reinterpret_cast<POINT*>(&r), 2);
        ::SetWindowPos(c, nullptr, r.left, r.top - dy, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    for (int i = 0; i < cardCount_; ++i) {
        cards_[i].top -= dy;
        cards_[i].bottom -= dy;
    }
    appliedScroll_ = scrollY_;
}

void Page::SetScroll(int y) {
    if (y < 0) y = 0;
    const int maxY = MaxScroll();
    if (y > maxY) y = maxY;
    if (y == scrollY_ && y == appliedScroll_) return;
    scrollY_ = y;
    ApplyScroll();
    UpdateScrollBar();
    ::InvalidateRect(hwnd_, nullptr, TRUE);
}

bool Page::OnWheel(int delta) {
    if (MaxScroll() <= 0 || delta == 0) return false;
    UINT lines = 3;
    ::SystemParametersInfoW(SPI_GETWHEELSCROLLLINES, 0, &lines, 0);
    if (lines == 0 || lines == WHEEL_PAGESCROLL) lines = 3;
    const int step = S_(32) * static_cast<int>(lines);
    SetScroll(scrollY_ - (delta / WHEEL_DELTA) * step);
    return true;
}

void Page::ScrollIntoView(HWND ctl) {
    if (!ctl || !hwnd_ || MaxScroll() <= 0) return;
    RECT r{};
    ::GetWindowRect(ctl, &r);
    ::MapWindowPoints(nullptr, hwnd_, reinterpret_cast<POINT*>(&r), 2);
    if (r.top < 0) SetScroll(scrollY_ + r.top - S_(8));
    else if (r.bottom > lastHeight_) SetScroll(scrollY_ + r.bottom - lastHeight_ + S_(8));
}

void Page::Relayout() {
    if (lastWidth_ > 0) Layout(lastWidth_, lastHeight_);
}

void Page::ApplyTheme() {
    for (HWND c = ::GetWindow(hwnd_, GW_CHILD); c; c = ::GetWindow(c, GW_HWNDNEXT)) {
        wchar_t cls[32];
        ::GetClassNameW(c, cls, 32);
        if (EqualsI(cls, L"Button")) theme::ApplyToControl(c, theme::Control::Button);
        else if (EqualsI(cls, L"Edit")) theme::ApplyToControl(c, theme::Control::Edit);
        else if (EqualsI(cls, L"ComboBox")) theme::ApplyToControl(c, theme::Control::Combo);
        else if (EqualsI(cls, UPDOWN_CLASSW)) theme::ApplyToControl(c, theme::Control::Spin);
    }
    if (tip_) theme::ApplyToControl(tip_, theme::Control::Tooltip);
    ::RedrawWindow(hwnd_, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}

void Page::OnFontsChanged() {
    ui::SetFontForChildren(hwnd_, fonts_.normal.Get());
    ::SendMessageW(title_, WM_SETFONT, reinterpret_cast<WPARAM>(fonts_.title.Get()), FALSE);
}

HWND Page::Add(const wchar_t* cls, const wchar_t* text, DWORD style, int id, DWORD exStyle) {
    return ui::Child(hwnd_, cls, text, style, id, exStyle);
}

HWND Page::AddTitle(S text, wchar_t glyph) {
    HWND title = Add(L"STATIC", i18n::Tr(text), SS_LEFT | WS_GROUP, nextTitleId_++);
    if (glyph && title && rowIconCount_ < kMaxRowIcons) {
        if (HWND icon = ui::CreateRowIcon(hwnd_, glyph, &fonts_)) rowIcons_[rowIconCount_++] = {title, icon};
    }
    return title;
}

HWND Page::IconFor(HWND title) const {
    for (int i = 0; i < rowIconCount_; ++i)
        if (rowIcons_[i].title == title) return rowIcons_[i].icon;
    return nullptr;
}

void Page::SetTitleDimmed(HWND title, bool dimmed) const {
    ui::SetDimmed(title, dimmed);
    if (HWND icon = IconFor(title)) ui::SetDimmed(icon, dimmed);
}

HWND Page::AddDesc(S text) { return Add(L"STATIC", i18n::Tr(text), SS_LEFT | SS_NOPREFIX, nextDescId_++); }

HWND Page::AddToggle(S text, int id) {
    HWND h = Add(L"BUTTON", i18n::Tr(text), BS_AUTOCHECKBOX | WS_TABSTOP | WS_GROUP, id);
    ui::MakeCustom(h, ui::CustomKind::Toggle);
    return h;
}

UINT Page::Dpi() const { return hwnd_ ? ::GetDpiForWindow(hwnd_) : 96; }

int Page::FieldHeight() const { return ui::LineHeight(fonts_.normal.Get()) + S_(12); }
