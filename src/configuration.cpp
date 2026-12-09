#include "configuration.h"

#include <Preferences.h>

namespace {
constexpr char kNvsNamespace[] = "svitlobot";
constexpr char kWifiSsidKey[] = "wifi_ssid";
constexpr char kWifiPassKey[] = "wifi_pass";
constexpr char kPingUrlKey[] = "ping_url";
constexpr char kReportEnabledKey[] = "report_enabled";

constexpr size_t kMaxWifiSsidLength = 32;
constexpr size_t kMaxWifiPassLength = 64;
constexpr size_t kMaxPingUrlLength = 256;
}  // namespace

bool AppConfig::load() {
    wifiSsid = "";
    wifiPass = "";
    pingUrl = "";
    reportEnabled = true;

    Preferences preferences;
    if (!preferences.begin(kNvsNamespace, true)) {
        return false;
    }

    wifiSsid = preferences.getString(kWifiSsidKey, "");
    wifiPass = preferences.getString(kWifiPassKey, "");
    pingUrl = preferences.getString(kPingUrlKey, "");
    reportEnabled = preferences.getBool(kReportEnabledKey, true);
    preferences.end();

    return true;
}

bool AppConfig::save() const {
    if (!isValid()) {
        return false;
    }

    Preferences preferences;
    if (!preferences.begin(kNvsNamespace, false)) {
        return false;
    }

    const size_t ssidBytes = preferences.putString(kWifiSsidKey, wifiSsid);
    const size_t passBytes = preferences.putString(kWifiPassKey, wifiPass);
    const size_t urlBytes = preferences.putString(kPingUrlKey, pingUrl);
    const size_t reportBytes = preferences.putBool(kReportEnabledKey, reportEnabled);
    preferences.end();

    const bool passwordSaved = wifiPass.isEmpty() || passBytes == wifiPass.length();
    return ssidBytes == wifiSsid.length() && passwordSaved &&
           urlBytes == pingUrl.length() && reportBytes == sizeof(uint8_t);
}

bool AppConfig::saveReset() const {
    // Save without validation - allows empty SSID for reset state
    Preferences preferences;
    if (!preferences.begin(kNvsNamespace, false)) {
        return false;
    }

    const size_t ssidBytes = preferences.putString(kWifiSsidKey, wifiSsid);
    const size_t passBytes = preferences.putString(kWifiPassKey, wifiPass);
    const size_t urlBytes = preferences.putString(kPingUrlKey, pingUrl);
    const size_t reportBytes = preferences.putBool(kReportEnabledKey, reportEnabled);
    preferences.end();

    const bool passwordSaved = wifiPass.isEmpty() || passBytes == wifiPass.length();
    return ssidBytes == wifiSsid.length() && passwordSaved &&
           urlBytes == pingUrl.length() && reportBytes == sizeof(uint8_t);
}

bool AppConfig::isValid() const {
    return !wifiSsid.isEmpty() && wifiSsid.length() <= kMaxWifiSsidLength &&
           wifiPass.length() <= kMaxWifiPassLength && isValidPingUrl(pingUrl);
}

bool AppConfig::isValidPingUrl(const String &url) {
    return url.length() <= kMaxPingUrlLength &&
           (url.startsWith("http://") || url.startsWith("https://"));
}
