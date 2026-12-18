// Awake string table (simplified Chinese, built in).
// (C) 2026 Salvatore Meschini. MIT License.
//
// X(EnumId, "translation.key", L"text")
// Placeholders are positional: {0}, {1}, ... An '&' marks a menu or dialog mnemonic.
// Keep this file in UTF-8.

// Notifications and power requests
X(NotifyFirstRunTitle, "notify.first_run.title", L"Awake 正在运行")
X(NotifyFirstRunText, "notify.first_run.text", L"Awake 正在此处运行。单击指示灯可查看选项。")
X(PowerReason, "power.reason", L"Awake 正在使此电脑保持唤醒状态")

// Tray tooltip
X(TipOff, "tooltip.off", L"Awake：已关闭")
X(TipActive, "tooltip.active", L"Awake：活动")
X(TipPausedBattery, "tooltip.paused_battery", L"Awake：已暂停（使用电池）")
X(TipPausedLocked, "tooltip.paused_locked", L"Awake：已暂停（电脑已锁定）")

// Tray menu
X(MenuActive, "menu.active", L"活动(&A)")
X(MenuScreenOff, "menu.screen_off", L"立即关闭屏幕(&O)")
X(MenuSettings, "menu.settings", L"设置(&T)…")
X(MenuExit, "menu.exit", L"退出(&X)")

// Common buttons and controls
X(BtnSave, "button.save", L"保存(&S)")
X(BtnCancel, "button.cancel", L"取消")
X(ToggleOn, "toggle.on", L"开")
X(ToggleOff, "toggle.off", L"关")

// Settings window
X(SetTitle, "settings.title", L"Awake 设置")
X(SetGeneral, "settings.general", L"常规")
X(SetTheme, "settings.theme", L"主题(&T)")
X(SetThemeDesc, "settings.theme.desc", L"选择 Awake 窗口和菜单的外观。")
X(ThemeSystem, "theme.system", L"系统默认")
X(ThemeLight, "theme.light", L"浅色")
X(ThemeDark, "theme.dark", L"深色")
X(SetAutostart, "settings.autostart", L"登录 Windows 时启动 Awake(&I)")
X(SetAutostartDesc, "settings.autostart.desc", L"Awake 会在通知区域中静默启动。")
X(SetAutostartDisabled, "settings.autostart.disabled", L"已在任务管理器 → 启动应用中禁用")
X(SetTrayIcons, "settings.tray_icons", L"通知区域图标")
X(SetTrayIconsDesc, "settings.tray_icons.desc", L"让通知区域中的所有图标始终显示在时钟旁边，包括你特意隐藏的图标。")
X(SetTrayIconsShow, "settings.tray_icons.show", L"显示所有图标(&A)")
X(SetTrayIconsDone, "settings.tray_icons.done", L"已设为可见的图标：{0}")
X(SetTrayIconsNone, "settings.tray_icons.none", L"所有图标均已可见。")
X(SetTrayIconsFailed, "settings.tray_icons.failed", L"Awake 无法更改通知区域设置。")
X(SetMethod, "settings.method", L"如何使电脑保持唤醒")
X(MethodInput, "method.input", L"假装我仍在使用电脑(&P)")
X(MethodInputTip, "method.input.tip", L"当你没有触碰键盘或鼠标时，Awake 会每隔一段时间按下一个任何程序都不使用的键。Windows 和 Teams 等应用会认为你仍在电脑前，因此不会进入睡眠、不会启动屏幕保护程序，也不会显示“离开”状态。")
X(MethodPower, "method.power", L"仅使电脑和屏幕保持开启(&J)")
X(MethodPowerTip, "method.power.tip", L"Awake 会礼貌地请求 Windows 不要进入睡眠或关闭屏幕，而不会按下任何键。屏幕保护程序、自动锁定以及聊天应用中的“离开”状态仍可能出现。")
X(MethodSystem, "method.system", L"保持电脑开启，但允许关闭屏幕(&S)")
X(MethodSystemTip, "method.system.tip", L"Awake 会请求 Windows 不要进入睡眠，而不会按下任何键，屏幕则照常关闭。下载、备份和其他程序会继续运行。屏幕保护程序、自动锁定以及聊天应用中的“离开”状态仍可能出现。如果开启了“电脑锁定时暂停”，电脑可能会在锁定后立即进入睡眠。")
X(MethodBoth, "method.both", L"两者同时使用（最强）(&B)")
X(MethodBothTip, "method.both.tip", L"同时使用这两种方法。如果单独使用其中一种不够，请选择此项。")
X(SetKey, "settings.key", L"要使用的键(&K)")
X(SetKeyDesc, "settings.key.desc", L"选择一个你的所有程序都不使用的键。")
X(KeyRecommended, "key.recommended", L"{0}（推荐）")
X(KeyMouse, "key.mouse", L"不可见的鼠标微移（不按键）")
X(KeyCustom, "key.custom", L"自定义键码…")
X(SetCustomKey, "settings.custom_key", L"键码(&C)")
X(SetCustomKeyDesc, "settings.custom_key.desc", L"十六进制虚拟键码，范围为 0x01 到 0xFE。")
X(SetCustomKeyInvalid, "settings.custom_key.invalid", L"无法使用此键码。不允许使用鼠标按钮、Windows、Alt、Shift、Ctrl、锁定键、Print Screen、睡眠键、媒体键和浏览器键。")
X(SetFullPress, "settings.full_press", L"完整地按下并释放该键(&F)")
X(SetFullPressDesc, "settings.full_press.desc", L"仅当电脑仍会进入睡眠时才开启此选项。")
X(SetFullPressTip, "settings.full_press.tip", L"通常 Awake 只发送“键已释放”信号，程序会忽略该信号。仅当电脑仍会进入睡眠时才开启此选项。")
X(SetIdle, "settings.idle", L"空闲达到以下时间后开始工作(&D)")
X(SetIdleDesc, "settings.idle.desc", L"未使用键盘或鼠标的秒数，范围为 10 到 590。")
X(SetIdleInvalid, "settings.idle.invalid", L"请输入 10 到 590 之间的秒数。")
X(SetPause, "settings.pause", L"何时暂停")
X(SetPauseLocked, "settings.pause_locked", L"电脑锁定时暂停(&O)")
X(SetPauseLockedDesc, "settings.pause_locked.desc", L"电脑锁定时可以正常进入睡眠。")
X(SetOnlyAc, "settings.only_ac", L"仅在接通电源时运行（使用电池时暂停）(&G)")
X(SetOnlyAcDesc, "settings.only_ac.desc", L"节省电池电量：电脑使用电池供电时，Awake 不执行任何操作。")
X(SetOnlyAcNoBattery, "settings.only_ac.no_battery", L"此电脑没有电池，因此此选项不适用。")
X(SetSaveFailed, "settings.save_failed", L"Awake 无法保存其设置文件。")

// Settings window: navigation tabs
X(TabGeneral, "tab.general", L"常规")
X(TabKeepAwake, "tab.keep_awake", L"保持唤醒")
X(TabPause, "tab.pause", L"暂停")
