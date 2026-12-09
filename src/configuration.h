#pragma once

#include <Arduino.h>

struct AppConfig {
    String wifiSsid;
    String wifiPass;
    String pingUrl;
    bool reportEnabled = true;

    bool load();
    bool save() const;
    bool saveReset() const;  // Save without validation (for factory reset)
    bool isValid() const;

    static bool isValidPingUrl(const String &url);
};
