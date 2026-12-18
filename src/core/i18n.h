// Built-in simplified Chinese strings and placeholder formatting.
// (C) 2026 Salvatore Meschini. MIT License.
#pragma once

#include "util/wstr.h"

#include <cstddef>
#include <span>
#include <string_view>

enum class S : uint16_t {
#define X(id, key, text) id,
#include "core/strings.inc"
#undef X
    Count_
};

namespace i18n {

constexpr size_t kStringCount = static_cast<size_t>(S::Count_);

const wchar_t* Tr(S id);

// Replaces {0}..{9} with args. Unknown or out-of-range placeholders are copied unchanged.
size_t Format(wchar_t* out, size_t cap, std::wstring_view pattern, std::span<const std::wstring_view> args);

template <size_t N, typename... A>
void Fmt(WBuf<N>& out, std::wstring_view pattern, const A&... args) {
    const std::wstring_view list[] = {std::wstring_view(args)...};
    Format(out.data(), N, pattern, list);
    out.SyncLength();
}

template <size_t N, typename... A>
void FmtId(WBuf<N>& out, S id, const A&... args) {
    Fmt(out, Tr(id), args...);
}

// Removes '&' mnemonics (and a trailing CJK "(&X)") for use in places that do not show mnemonics.
void StripMnemonic(std::wstring_view in, wchar_t* out, size_t cap);

}  // namespace i18n
