// Built-in simplified Chinese strings.
// (C) 2026 Salvatore Meschini. MIT License.
#include "core/i18n.h"

namespace i18n {

namespace {

const wchar_t* const kText[] = {
#define X(id, key, text) text,
#include "core/strings.inc"
#undef X
};

static_assert(sizeof(kText) / sizeof(kText[0]) == kStringCount, "string table mismatch");

}  // namespace

const wchar_t* Tr(S id) {
    auto i = static_cast<size_t>(id);
    return i < kStringCount ? kText[i] : L"";
}

size_t Format(wchar_t* out, size_t cap, std::wstring_view pattern, std::span<const std::wstring_view> args) {
    if (cap == 0) return 0;
    size_t n = 0;
    auto put = [&](std::wstring_view s) {
        for (wchar_t c : s) {
            if (n + 1 >= cap) return;
            out[n++] = c;
        }
    };
    for (size_t i = 0; i < pattern.size(); ++i) {
        wchar_t c = pattern[i];
        if (c == L'{' && i + 2 < pattern.size() && pattern[i + 1] >= L'0' && pattern[i + 1] <= L'9' &&
            pattern[i + 2] == L'}') {
            size_t idx = static_cast<size_t>(pattern[i + 1] - L'0');
            if (idx < args.size()) {
                put(args[idx]);
                i += 2;
                continue;
            }
        }
        put({&c, 1});
    }
    out[n] = L'\0';
    return n;
}

void StripMnemonic(std::wstring_view in, wchar_t* out, size_t cap) {
    if (cap == 0) return;
    size_t n = 0;
    for (size_t i = 0; i < in.size(); ++i) {
        // CJK style "(&X)": drop the whole group.
        if (in[i] == L'(' && i + 3 < in.size() && in[i + 1] == L'&' && in[i + 3] == L')') {
            i += 3;
            continue;
        }
        if (in[i] == L'&') {
            if (i + 1 < in.size() && in[i + 1] == L'&') {
                if (n + 1 < cap) out[n++] = L'&';
                ++i;
            }
            continue;
        }
        if (n + 1 < cap) out[n++] = in[i];
    }
    out[n] = L'\0';
}

}  // namespace i18n
