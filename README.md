# Awake

Sound familiar?

- You stop typing for five minutes to read a long document or take a phone call, and Teams turns you yellow
  and tells everyone you're **Away**.
- You start a big download, a backup or a long build, come back an hour later and find the PC went to sleep
  halfway through.
- You're giving a presentation, following a video tutorial or watching a log scroll by, and the screen keeps
  going dark.
- You connect to your office PC from home, only to find it asleep. (Awake can't wake a PC that's already
  asleep, so leave it Active on the office PC before you head home, and keep *Pause while the PC
  is locked* turned off.)
- You changed the power settings "just for today" and forgot to change them back.
- You want the PC to stay awake during working hours but sleep at night and over the weekend.

Awake sorts all of this out with one click, and undoes it just as easily.

Awake is a small Windows tray app that keeps your PC awake. While it's on, the PC won't go to sleep, the
screen stays on, and chat apps such as Teams keep showing you as available. When you're done, one click turns
it off and Windows goes back to normal.

It's a single portable `.exe`: no installer, no runtime to install, no background service. It uses practically
no CPU and very little memory. The interface is in Simplified Chinese.

## Features

- The notification-area icon tells you what's going on at a glance:
  - a **coffee cup** while Awake is running;
  - a **red ball** only after Awake has been turned off.
- Keep the PC awake until you say otherwise (**活动**).
- Several ways to keep the PC awake, including one that lets the screen turn off while downloads and backups keep
  running (see [Settings](#settings)).
- Optionally pauses while the PC is locked or running on battery.
- Light and dark mode that follow Windows, high contrast support, and sharp text at any display scaling.
- Settings stay in `Awake.ini` next to the exe. Awake does not create a settings folder anywhere else.
- Runs on Windows 10 1809 or later and Windows 11, on x64 and ARM64 PCs.

## Getting started

Awake lives at [github.com/salvatoremeschini/awake](https://github.com/salvatoremeschini/awake). Download the
latest version from the [Releases page](https://github.com/salvatoremeschini/awake/releases). There are
four zips that all work the same way:

| Zip | For |
|---|---|
| [`Awake-mingw-x64.zip`](https://github.com/salvatoremeschini/awake/releases/latest/download/Awake-mingw-x64.zip) | Most PCs (Intel or AMD, 64-bit). Pick this one if you're not sure. |
| [`Awake-msvc-x64.zip`](https://github.com/salvatoremeschini/awake/releases/latest/download/Awake-msvc-x64.zip) | Intel or AMD, 64-bit, built with Visual Studio (MSVC) |
| [`Awake-msvc-arm64.zip`](https://github.com/salvatoremeschini/awake/releases/latest/download/Awake-msvc-arm64.zip) | ARM PCs (Snapdragon, Windows on ARM) |
| [`Awake-intel-x64.zip`](https://github.com/salvatoremeschini/awake/releases/latest/download/Awake-intel-x64.zip) | Intel or AMD, 64-bit, built with Intel oneAPI |

Unzip it anywhere: there's nothing to install. Then run `Awake.exe`. No window opens; look for the coffee cup in the notification area instead. Windows 11 puts new icons
in the overflow area (behind the `^` arrow), so on Windows 11 22H2 or later Awake moves its icon next to the clock
the first time it runs from a folder. It does this only once: if you hide the icon again, for example in Windows
Settings > Personalization > Taskbar > Other system tray icons, Awake leaves it hidden. The first time you run it,
Awake also shows a short notification to help you find it.

Click the icon with either mouse button (or select it with the keyboard and press Enter) to open the menu:

| Menu item | What it does |
|---|---|
| 活动 | Keeps the PC awake until you turn it off. Click it again to turn Awake off. |
| 立即关闭屏幕 | Turns the screen off a second later; any key or mouse movement turns it back on. Shown only when the method doesn't press keys (see *保持唤醒* below), because a key press would turn the screen straight back on. |
| 设置… | Opens the Settings window. |
| 退出 | Closes Awake. Windows goes back to its normal power settings. |

Clicking the item that's already ticked turns it off. Hover over the icon to see
what Awake is doing, for example "Awake：活动".

If you start `Awake.exe` while it's already running, it simply opens Settings in the copy that's running.

Command-line options:

- `--settings` opens the Settings window once Awake has started.
- `--autostart` is what the "Start Awake when I sign in" entry uses. It skips the first-run notification, and if
  Awake is already running, this second copy just exits instead of opening Settings.

## Settings

The Settings window has a tab for each group of options down the left-hand side. Press Ctrl+Tab and
Ctrl+Shift+Tab to move between tabs. **Save** applies everything straight away, with no need to restart; **Cancel**,
Esc or closing the window throws your changes away.

**General**

- *Theme*: System default, Light or Dark.
- *Start Awake when I sign in to Windows*: adds Awake to (or removes it from) your startup apps. The entry points
  at the `Awake.exe` that is running now, so moving the program and starting it again updates the path. If you've
  turned it off in Task Manager, Settings tells you so rather than quietly overriding your choice.
- *Notification area icons*: **Show all icons** makes every icon in the notification area visible next to the
  clock, not just Awake's, including the ones you hid on purpose. It works straight away (Save and Cancel don't
  affect it), and the line under the button says how many icons it changed. There's no undo: hide an icon again in
  Windows Settings > Personalization > Taskbar > Other system tray icons. Apps you install or update later can
  still start hidden. The row is shown on Windows 11 22H2 and later only.

**Keep awake**

- *Pretend I'm still using the PC* (the default): every so often, while you're not touching the keyboard or mouse,
  Awake presses a key that no program uses. Windows and apps such as Teams think you're still there, so there's no
  sleep, no screen saver and no "Away" status. It never does this while you're typing or moving the mouse.
- *Just keep the PC and screen on*: Awake asks Windows not to sleep or turn the screen off, without pressing any
  keys. The screen saver, the automatic lock and the "Away" status in chat apps can still kick in. You can see
  the request by running `powercfg /requests` in an administrator command prompt.
- *Keep the PC on, but let the screen turn off*: like the previous one, but Awake only asks Windows not to sleep,
  so the screen turns off after the usual timeout while downloads, backups and other programs keep running. Chat
  apps will show you as "Away". If *Pause while the PC is locked* is also on and Windows locks when the screen
  turns off, the PC can sleep once it locks.
- *Both (strongest)*: uses *Pretend I'm still using the PC* and *Just keep the PC and screen on* at once.
- *Key to use*: F13 to F24 (F15 is the default), an invisible mouse nudge that doesn't move the pointer, or a
  custom virtual-key code in hexadecimal. Keys that could cause trouble (mouse buttons, Windows, Alt, Shift, Ctrl,
  the Menu key, the lock keys, Print Screen, Pause, Sleep, the IME keys, and the media, volume, browser and app
  launch keys) aren't accepted.
- *Press and release the key fully*: normally Awake only sends the "key released" signal, which programs ignore.
  Only turn this on if your PC still goes to sleep.
- *Act after I've been idle for*: how many seconds without keyboard or mouse input before Awake steps in
  (10 to 590, 50 by default). The shortest sleep and screen timeouts Windows offers are one minute.

**Pause**

- *Pause while the PC is locked*: lets the PC sleep as usual while it's locked.
- *Only when plugged in*: Awake does nothing while the PC is running on battery. On PCs without a battery the
  option is greyed out.

### Where your settings live

Awake always reads and writes `Awake.ini` in the same folder as `Awake.exe`. It does not create `%APPDATA%\Awake`
or any other settings folder. The folder that holds the exe must be writable. It's a plain UTF-8 text file; if you
edit it by hand and get something wrong, Awake falls back to the default value instead of refusing to start.
When *Start Awake when I sign in* is on, the startup entry is updated to the `Awake.exe` that is running now.

### What's in Awake.ini

Settings saves everything at once, so you rarely need to touch the file. If you do, close Awake first: it rewrites
the whole file when it saves, which also drops any comments you added. A value Awake doesn't understand keeps its
default, and unknown keys are ignored. Switches take `1` or `0` (`true`/`false`, `yes`/`no` and `on`/`off` work
too), and anything after a `;` is a comment.

```ini
[General]
Theme=System

[KeepAwake]
Mode=Active
Method=Input
Key=F15
IdleSeconds=50
```

| Section | Key | What it holds | Default |
|---|---|---|---|
| `[Awake]` | `FirstRunDone` | `1` once the first-run notification has been shown. | `0` |
| | `SchemaVersion` | The file format version, written by Awake for future use. | `1` |
| `[General]` | `Theme` | `System`, `Light` or `Dark`. | `System` |
| `[KeepAwake]` | `Mode` | `Off` or `Active`. | `Active` |
| | `Method` | `Input` (*Pretend I'm still using the PC*), `PowerRequest` (*Just keep the PC and screen on*), `SystemOnly` (*Keep the PC on, but let the screen turn off*) or `Both`. | `Input` |
| | `Key` | `F13` to `F24`, `MouseNudge`, or a virtual-key code in hexadecimal such as `0x7E`. Keys that could cause trouble are refused. | `F15` |
| | `FullKeyPress` | `1` sends a full key press instead of only the key release. | `0` |
| | `IdleSeconds` | Seconds of inactivity before Awake steps in, `10` to `590`. | `50` |
| | `PauseWhenLocked` | `1` lets the PC sleep while it's locked. | `0` |
| | `OnlyOnAC` | `1` makes Awake do nothing on battery. | `0` |
| `[Windows]` | `SettingsPos` | Where the Settings window was last closed: `x,y,width,height` in screen pixels. | Centred on the monitor with the mouse pointer |

## For developers

Want to build Awake yourself, find your way around the source code, or see how it keeps the PC awake? That's all in
[DEVELOPMENT.md](https://github.com/salvatoremeschini/awake/blob/main/DEVELOPMENT.md).

## What's new

Each version's new features, changes and fixes are listed in
[CHANGELOG.md](https://github.com/salvatoremeschini/awake/blob/main/CHANGELOG.md).

## License

Awake is released under the MIT License. See [LICENSE](LICENSE).

Copyright (c) 2026 [Salvatore Meschini](https://github.com/salvatoremeschini)

The coffee-cup icon is [Martin Berube's coffee icon](https://www.iconarchive.com/show/food-icons-by-martin-berube/coffee-icon.html), used as freeware.
