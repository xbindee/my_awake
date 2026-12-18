// Settings file location and atomic writes.
// (C) 2026 Salvatore Meschini. MIT License.
#include "system/settings_store.h"

#include "core/ini.h"

namespace {

bool FileExists(const wchar_t* path) {
    const DWORD attr = ::GetFileAttributesW(path);
    return attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY);
}

}  // namespace

void SettingsStore::Init(const wchar_t* exeDir) {
    path_.Assign(exeDir);
    path_.Append(L"\\Awake.ini");
}

SettingsStore::LoadResult SettingsStore::Load(Settings& s) {
    DWORD error = ERROR_SUCCESS;
    for (int attempt = 0; attempt < 5; ++attempt) {
        ini::Document doc;
        // Inline ';' comments are allowed in every section of the settings file.
        if (doc.Load(path_.c_str(), {nullptr}, &error)) {
            ReadSettings(doc, s);
            return LoadResult::Loaded;
        }
        if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND) {
            missingAtLoad_ = true;
            return LoadResult::Missing;
        }
        if (error != ERROR_SHARING_VIOLATION && error != ERROR_LOCK_VIOLATION) break;
        ::Sleep(100);  // briefly locked by a sync or backup tool: try again
    }
    readOnly_ = true;
    return LoadResult::Unreadable;
}

bool SettingsStore::Save(const Settings& s) {
    if (readOnly_) return false;
    // Nothing was found at load time, so the settings in memory started from the defaults. A file that exists now
    // was created after startup: keep it rather than replace it.
    if (missingAtLoad_ && FileExists(path_.c_str())) {
        readOnly_ = true;
        return false;
    }
    ini::Writer w;
    WriteSettings(s, w);
    if (!w.WriteAtomic(path_.c_str())) return false;
    missingAtLoad_ = false;
    return true;
}
