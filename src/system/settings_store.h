// The settings file lives next to the exe and is written atomically.
// (C) 2026 Salvatore Meschini. MIT License.
#pragma once

#include "core/settings.h"
#include "util/wstr.h"

class SettingsStore {
public:
    enum class LoadResult { Loaded, Missing, Unreadable };

    // Always Awake.ini in the exe folder. Nothing is created under %APPDATA% or any other directory.
    void Init(const wchar_t* exeDir);
    // Missing = no settings file (first run). Unreadable = the file exists but could not be read even after a few
    // retries (locked by a sync tool, I/O error, too large); saving is then disabled for the session so the
    // user's file is never overwritten with defaults.
    LoadResult Load(Settings& s);
    // Writes atomically next to the exe. A failed write is not retried in another folder.
    // After a Missing load, a file that has appeared since is never replaced: saving is disabled for the session
    // instead, as for an Unreadable file.
    bool Save(const Settings& s);
    const wchar_t* Path() const { return path_.c_str(); }

private:
    WBuf<kMaxPath> path_;
    bool readOnly_ = false;
    bool missingAtLoad_ = false;  // Load found no file and nothing has been written since
};
