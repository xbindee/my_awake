// Settings model tests.
// (C) 2026 Salvatore Meschini. MIT License.
#include "test.h"

#include "core/ini.h"
#include "core/settings.h"

#include <cstring>

namespace {

void Read(const char* text, Settings& s) {
    ini::Document d;
    d.Parse({reinterpret_cast<const uint8_t*>(text), std::strlen(text)}, {nullptr});
    ReadSettings(d, s);
}

}  // namespace

TEST(settings_defaults) {
    Settings s;
    CHECK(!s.firstRunDone);
    CHECK(s.mode == Mode::Active);
    CHECK(s.method == Method::Input);
    CHECK(s.key.vk == VK_F15 && !s.key.mouse);
    CHECK(!s.fullKeyPress);
    CHECK_EQ(s.idleSeconds, 50);
    CHECK(!s.pauseWhenLocked && !s.onlyOnAc);
    CHECK(s.theme == Theme::System);
    CHECK(!s.settingsPos.valid);
}

TEST(settings_read_values) {
    Settings s;
    Read(
        "[Awake]\nFirstRunDone=1\n[General]\nTheme=Dark\n[KeepAwake]\nMode=Off   ; comment\n"
        "Method=Both\nKey=F20\nFullKeyPress=1\nIdleSeconds=120\nPauseWhenLocked=1\nOnlyOnAC=1\n"
        "[Windows]\nSettingsPos=-100,200,900,500\n",
        s);
    CHECK(s.firstRunDone);
    CHECK(s.theme == Theme::Dark);
    CHECK(s.mode == Mode::Off);
    CHECK(s.method == Method::Both);
    CHECK(s.key.vk == VK_F20 && !s.key.mouse);
    CHECK(s.fullKeyPress);
    CHECK_EQ(s.idleSeconds, 120);
    CHECK(s.pauseWhenLocked && s.onlyOnAc);
    CHECK(s.settingsPos.valid && s.settingsPos.x == -100 && s.settingsPos.y == 200);
    CHECK(s.settingsPos.w == 900 && s.settingsPos.h == 500);
}

TEST(settings_clamping_and_garbage) {
    Settings s;
    Read(
        "[General]\nTheme=Purple\n[KeepAwake]\nMode=Scheduled\nMethod=Magic\nKey=0x5B\n"
        "FullKeyPress=maybe\nIdleSeconds=5\nPauseWhenLocked=2\n[Windows]\nSettingsPos=1\n",
        s);
    Settings def;
    CHECK(s.theme == def.theme);
    CHECK(s.mode == Mode::Active);  // Scheduled is no longer a mode
    CHECK(s.method == Method::Input);
    CHECK(s.key == def.key);  // 0x5B is the Windows key
    CHECK(!s.fullKeyPress);
    CHECK_EQ(s.idleSeconds, 50);
    CHECK(!s.pauseWhenLocked);
    CHECK(!s.settingsPos.valid);
    Read("[Windows]\nSettingsPos=30,40\n", s);  // the older "x,y" form
    CHECK(s.settingsPos.valid && s.settingsPos.x == 30 && s.settingsPos.w == 0);
    Read("[KeepAwake]\nIdleSeconds=591\n", s);
    CHECK_EQ(s.idleSeconds, 50);
    Read("[KeepAwake]\nIdleSeconds=590\n", s);
    CHECK_EQ(s.idleSeconds, 590);
}

TEST(settings_switch_spellings) {
    Settings s;
    Read("[KeepAwake]\nFullKeyPress=true\nPauseWhenLocked=YES\nOnlyOnAC=on\n", s);
    CHECK(s.fullKeyPress && s.pauseWhenLocked && s.onlyOnAc);
    Read("[KeepAwake]\nFullKeyPress=false\nPauseWhenLocked=no\nOnlyOnAC=Off\n", s);
    CHECK(!s.fullKeyPress && !s.pauseWhenLocked && !s.onlyOnAc);
    Read("[KeepAwake]\nFullKeyPress=1\nPauseWhenLocked=1\nOnlyOnAC=1\n", s);
    Read("[KeepAwake]\nFullKeyPress=0\nPauseWhenLocked=0\nOnlyOnAC=0\n", s);
    CHECK(!s.fullKeyPress && !s.pauseWhenLocked && !s.onlyOnAc);
    // Names are not case-sensitive.
    Read("[KeepAwake]\nMode=off\nMethod=powerrequest\nKey=mousenudge\n[General]\nTheme=LIGHT\n", s);
    CHECK(s.mode == Mode::Off && s.method == Method::PowerRequest && s.key.mouse && s.theme == Theme::Light);
    Read("[KeepAwake]\nMethod=systemonly\n", s);
    CHECK(s.method == Method::SystemOnly);
}

TEST(settings_method_roundtrip) {
    for (Method m : {Method::Input, Method::PowerRequest, Method::Both, Method::SystemOnly}) {
        Settings a;
        a.method = m;
        ini::Writer w;
        WriteSettings(a, w);
        ini::Document d;
        auto bytes = w.Bytes();
        CHECK(d.Parse({reinterpret_cast<const uint8_t*>(bytes.data()), bytes.size()}, {nullptr}));
        Settings b;
        b.method = m == Method::Input ? Method::Both : Method::Input;  // must be overwritten
        ReadSettings(d, b);
        CHECK(b.method == m);
    }
    CHECK(UsesInput(Method::Input) && UsesInput(Method::Both));
    CHECK(!UsesInput(Method::PowerRequest) && !UsesInput(Method::SystemOnly));
}

TEST(settings_roundtrip) {
    Settings a;
    a.firstRunDone = true;
    a.theme = Theme::Light;
    a.mode = Mode::Off;
    a.method = Method::PowerRequest;
    a.key = {0x7E, false};
    a.fullKeyPress = true;
    a.idleSeconds = 33;
    a.pauseWhenLocked = true;
    a.onlyOnAc = true;
    a.settingsPos = {-5, -6, 700, 400, true};

    ini::Writer w;
    WriteSettings(a, w);
    ini::Document d;
    auto bytes = w.Bytes();
    CHECK(d.Parse({reinterpret_cast<const uint8_t*>(bytes.data()), bytes.size()}, {nullptr}));
    Settings b;
    ReadSettings(d, b);
    CHECK(b.firstRunDone);
    CHECK(b.theme == Theme::Light);
    CHECK(b.mode == Mode::Off);
    CHECK(b.method == Method::PowerRequest);
    CHECK(b.key == a.key);
    CHECK(b.fullKeyPress && b.idleSeconds == 33 && b.pauseWhenLocked && b.onlyOnAc);
    CHECK(b.settingsPos.valid && b.settingsPos.x == -5 && b.settingsPos.h == 400);
    // Removed features are not written back.
    const auto text = w.Bytes();
    CHECK(std::string_view(text.data(), text.size()).find("Durations") == std::string_view::npos);
    CHECK(std::string_view(text.data(), text.size()).find("Language") == std::string_view::npos);
    CHECK(std::string_view(text.data(), text.size()).find("[Schedule]") == std::string_view::npos);
    CHECK(std::string_view(text.data(), text.size()).find("ActiveUntil") == std::string_view::npos);
    CHECK(std::string_view(text.data(), text.size()).find("RecentUntil") == std::string_view::npos);

    a.key = {VK_F15, true};
    ini::Writer w2;
    WriteSettings(a, w2);
    ini::Document d2;
    auto b2 = w2.Bytes();
    d2.Parse({reinterpret_cast<const uint8_t*>(b2.data()), b2.size()}, {nullptr});
    Settings c;
    ReadSettings(d2, c);
    CHECK(c.key.mouse);
}

TEST(settings_key_validation) {
    for (uint32_t vk = 0x01; vk <= 0x06; ++vk) CHECK(!IsKeyAllowed(vk));
    CHECK(!IsKeyAllowed(0x00));
    CHECK(!IsKeyAllowed(0xFF));
    CHECK(!IsKeyAllowed(VK_LWIN) && !IsKeyAllowed(VK_RWIN));
    CHECK(!IsKeyAllowed(VK_MENU) && !IsKeyAllowed(VK_LMENU) && !IsKeyAllowed(VK_RMENU));
    CHECK(!IsKeyAllowed(VK_SHIFT) && !IsKeyAllowed(VK_CONTROL));
    CHECK(!IsKeyAllowed(VK_CAPITAL) && !IsKeyAllowed(VK_NUMLOCK) && !IsKeyAllowed(VK_SCROLL));
    CHECK(!IsKeyAllowed(VK_SNAPSHOT) && !IsKeyAllowed(VK_SLEEP) && !IsKeyAllowed(VK_PAUSE) && !IsKeyAllowed(VK_APPS));
    CHECK(!IsKeyAllowed(VK_LSHIFT) && !IsKeyAllowed(VK_RCONTROL));
    CHECK(!IsKeyAllowed(VK_KANA) && !IsKeyAllowed(VK_KANJI) && !IsKeyAllowed(VK_CONVERT) &&
          !IsKeyAllowed(VK_NONCONVERT) && !IsKeyAllowed(VK_MODECHANGE) && !IsKeyAllowed(VK_PACKET));
    CHECK(!IsKeyAllowed(VK_VOLUME_MUTE) && !IsKeyAllowed(VK_MEDIA_PLAY_PAUSE) && !IsKeyAllowed(VK_BROWSER_HOME));
    CHECK(!IsKeyAllowed(VK_LAUNCH_APP2));
    for (uint32_t vk = VK_F13; vk <= VK_F24; ++vk) CHECK(IsKeyAllowed(vk));
    CHECK(IsKeyAllowed(0x7E));
    CHECK(IsKeyAllowed(0xE8));

    KeySpec k;
    CHECK(ParseKey(L"F13", k) && k.vk == VK_F13);
    CHECK(ParseKey(L"f24", k) && k.vk == VK_F24);
    CHECK(!ParseKey(L"F12", k));
    CHECK(!ParseKey(L"F25", k));
    CHECK(ParseKey(L"0x7e", k) && k.vk == 0x7E);
    CHECK(!ParseKey(L"0x01", k));
    CHECK(!ParseKey(L"0x13", k));  // Pause
    CHECK(!ParseKey(L"0x100", k));
    CHECK(ParseKey(L"mousenudge", k) && k.mouse);
    wchar_t buf[16];
    FormatKey({0x0A, false}, buf, 16);
    CHECK(std::wstring_view(buf) == L"0x0A");
    FormatKey({VK_F15, false}, buf, 16);
    CHECK(std::wstring_view(buf) == L"F15");
}
