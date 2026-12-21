// SPDX-License-Identifier: MIT
#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace silkit::update {

// One entry of the remote apps.json catalog.
struct AppInfo {
    std::string id;
    std::string name;
    std::string version;
    std::string page;
    std::string download;
};

// Compare dotted numeric versions ("1.2.18" > "1.2.17").
// Returns < 0 when a < b, > 0 when a > b, 0 when equal. A leading "v" is
// ignored; non-numeric parts are treated as 0.
int CompareVersions(std::string_view a, std::string_view b);

// Parse the apps.json catalog. Returns false when the JSON is malformed or
// has no "apps" array. Individual entries missing id/version are skipped.
bool ParseAppCatalog(std::string_view json, std::vector<AppInfo>& out);

// Fetch the catalog over HTTPS and return the entry matching appId.
// timeoutMs applies to connect/send/receive. Returns false on any network,
// HTTP-status or parse failure (callers should fail silently).
bool FetchAppInfo(
    std::string_view appId,
    std::wstring_view url,
    AppInfo& out,
    int timeoutMs = 5000);

// Well-known values used by the About dialog.
const char* CatalogUrl() noexcept;  // https://www.emsoro.cn/assets/download/apps.json
const char* WebsiteUrl() noexcept;  // https://www.emsoro.cn
const char* SelfAppId() noexcept;   // silkit

} // namespace silkit::update
