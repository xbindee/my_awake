// String formatting tests.
// (C) 2026 Salvatore Meschini. MIT License.
#include "test.h"

#include "core/i18n.h"

TEST(i18n_format) {
    wchar_t out[64];
    const std::wstring_view args[] = {L"1 小时", L"12 分钟"};
    i18n::Format(out, 64, L"{1} 在 {0} 之前", args);
    CHECK(std::wstring_view(out) == L"12 分钟 在 1 小时 之前");
    i18n::Format(out, 64, L"{0}{0} {2} {x} {", args);
    CHECK(std::wstring_view(out) == L"1 小时1 小时 {2} {x} {");
    i18n::Format(out, 4, L"{0}{0}", args);
    CHECK(std::wstring_view(out) == L"1 小");

    WBuf<64> b;
    i18n::Fmt(b, L"Awake：活动，剩余 {0}", L"1 小时 12 分钟");
    CHECK(b.view() == L"Awake：活动，剩余 1 小时 12 分钟");
}

TEST(i18n_strip_mnemonic) {
    wchar_t out[64];
    i18n::StripMnemonic(L"Se&ttings\x2026", out, 64);
    CHECK(std::wstring_view(out) == L"Settings\x2026");
    i18n::StripMnemonic(L"\x8BBE\x7F6E(&T)\x2026", out, 64);
    CHECK(std::wstring_view(out) == L"\x8BBE\x7F6E\x2026");
    i18n::StripMnemonic(L"A && B", out, 64);
    CHECK(std::wstring_view(out) == L"A & B");
}

TEST(i18n_chinese_strings) {
    CHECK(std::wstring_view(i18n::Tr(S::MenuActive)) == L"活动(&A)");
    CHECK(std::wstring_view(i18n::Tr(S::MenuSettings)) == L"设置(&T)…");
    CHECK(i18n::kStringCount > 0);
    CHECK(i18n::Tr(static_cast<S>(i18n::kStringCount))[0] == L'\0');
}
