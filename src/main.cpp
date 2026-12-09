#include <Arduino.h>

#include <DNSServer.h>
#include <HTTPClient.h>
#include <WebServer.h>
#include <WiFi.h>
#include <esp_arduino_version.h>
#include <esp_system.h>

#include "configuration.h"
#include "logging.h"

namespace {
constexpr uint8_t kLedPin = 8;
constexpr uint8_t kBootButtonPin = 9;
constexpr uint8_t kDnsPort = 53;
constexpr char kApSsid[] = "Svitlobot detector";
constexpr char kHostname[] = "svitlobot";
constexpr char kUserAgent[] = "Svitlobot/1.0";
constexpr char kDefaultPingUrl[] = "http://api.svitlobot.in.ua/channelPing?channel_key=%D0%92%D0%B0%D1%88%20%D0%BA%D0%BB%D1%8E%D1%87";

constexpr uint32_t kWifiConnectTimeoutMs = 20000;
constexpr uint32_t kPingIntervalMs = 60000;
constexpr uint32_t kHttpConnectTimeoutMs = 10000;
constexpr uint32_t kHttpResponseTimeoutMs = 10000;
constexpr uint32_t kButtonSampleIntervalMs = 50;
constexpr uint16_t kButtonLongPressSamples = 100;
constexpr uint32_t kRestartDelayMs = 1500;
constexpr uint32_t kErrorBlinkIntervalMs = 500;
constexpr uint32_t kPortalRetryIntervalMs = 5000;

static_assert(kButtonSampleIntervalMs * kButtonLongPressSamples == 5000,
              "BOOT button long press must take five seconds");

enum class DeviceState {
    Connecting,
    Running,
    ConfigPortal,
    Error,
};

WebServer server(80);
DNSServer dnsServer;
AppConfig config;
DeviceState state = DeviceState::Error;

wl_status_t lastWiFiStatus = WL_DISCONNECTED;
uint32_t connectionStartedAt = 0;
uint32_t nextPingAt = 0;
uint32_t lastButtonSampleAt = 0;
uint16_t buttonLowSamples = 0;
uint32_t restartAt = 0;
bool restartPending = false;
uint32_t nextPortalRetryAt = 0;
uint32_t lastErrorBlinkAt = 0;
bool errorLedOn = false;

bool timeReached(uint32_t now, uint32_t deadline) {
    return static_cast<int32_t>(now - deadline) >= 0;
}

void setLed(bool on) {
    // The SuperMini onboard LED is active LOW.
    digitalWrite(kLedPin, on ? LOW : HIGH);
}

String htmlEscape(const String &value) {
    String escaped;
    escaped.reserve(value.length());

    for (size_t i = 0; i < value.length(); ++i) {
        switch (value[i]) {
            case '&':
                escaped += "&amp;";
                break;
            case '<':
                escaped += "&lt;";
                break;
            case '>':
                escaped += "&gt;";
                break;
            case '"':
                escaped += "&quot;";
                break;
            case '\'':
                escaped += "&#39;";
                break;
            default:
                escaped += value[i];
                break;
        }
    }

    return escaped;
}

void addNoCacheHeader() {
    server.sendHeader("Cache-Control", "no-store");
}

String getNeonStyle() {
    return R"CSS(
    :root {
      --bg: #0a0a0f;
      --fg: #e8e8f0;
      --muted: #6a6a7a;
      --accent: #00ffc8;
      --accent-dim: #00cc9f;
      --accent-glow: rgba(0, 255, 200, 0.6);
      --card: #12121a;
      --border: #2a2a3a;
      --error: #ff3366;
      --error-glow: rgba(255, 51, 102, 0.5);
      --success: #00ff88;
    }
    * { box-sizing: border-box; }
    @media (prefers-color-scheme: light) {
      :root {
        --bg: #f0f0f5;
        --fg: #1a1a2e;
        --muted: #6b6b7b;
        --accent: #00aa88;
        --accent-dim: #008866;
        --accent-glow: rgba(0, 170, 136, 0.5);
        --card: #ffffff;
        --border: #d0d0e0;
        --error: #cc0033;
        --error-glow: rgba(204, 0, 51, 0.4);
        --success: #00aa66;
      }
    }
    body {
      margin: 0; min-height: 100vh;
      font-family: 'Segoe UI', system-ui, -apple-system, sans-serif;
      background: var(--bg); color: var(--fg);
      display: flex; align-items: center; justify-content: center;
      padding: 2rem 1rem;
      background-image:
        radial-gradient(ellipse 80% 50% at 50% -20%, var(--accent-glow), transparent),
        radial-gradient(ellipse 60% 40% at 100% 100%, rgba(0, 255, 200, 0.15), transparent);
    }
    .card {
      width: 100%; max-width: 420px;
      background: var(--card);
      border: 1px solid var(--border);
      border-radius: 16px;
      padding: 2.5rem 2rem;
      box-shadow:
        0 0 0 1px var(--border),
        0 8px 32px rgba(0,0,0,0.4),
        inset 0 1px 0 rgba(255,255,255,0.05);
      position: relative;
      overflow: hidden;
    }
    .card::before {
      content: ''; position: absolute; top: 0; left: 0; right: 0; height: 3px;
      background: linear-gradient(90deg, var(--accent), #00aaff, var(--accent));
      background-size: 200% 100%;
      animation: shimmer 3s linear infinite;
    }
    @keyframes shimmer { to { background-position: -200% 0; } }
    h1 {
      margin: 0 0 0.5rem; font-size: 1.75rem; font-weight: 700;
      background: linear-gradient(135deg, var(--fg), var(--accent));
      -webkit-background-clip: text; -webkit-text-fill-color: transparent;
      background-clip: text;
      text-align: center;
      letter-spacing: -0.02em;
    }
    .subtitle {
      color: var(--muted); font-size: 0.95rem; text-align: center;
      margin-bottom: 2rem; line-height: 1.5;
    }
    .field { margin-bottom: 1.25rem; }
    label {
      display: block; margin-bottom: 0.5rem;
      font-size: 0.85rem; font-weight: 500; color: var(--fg);
      letter-spacing: 0.01em;
    }
    .input-wrap { position: relative; }
    input[type=text], input[type=password], input[type=url] {
      width: 100%; padding: 0.875rem 1rem;
      font-size: 1rem; font-family: inherit;
      background: var(--bg); color: var(--fg);
      border: 1px solid var(--border);
      border-radius: 10px;
      outline: none;
      transition: border-color 0.2s, box-shadow 0.2s, background 0.2s;
    }
    input::placeholder { color: var(--muted); opacity: 0.7; }
    input:hover { border-color: var(--accent-dim); }
    input:focus {
      border-color: var(--accent);
      box-shadow: 0 0 0 3px var(--accent-glow);
      background: var(--card);
    }
    .checkbox-wrap {
      display: flex; align-items: center; gap: 0.75rem;
      padding: 0.25rem 0.25rem;
    }
    .checkbox-wrap input[type=checkbox] {
      width: 1.125rem; height: 1.125rem; flex-shrink: 0;
      accent-color: var(--accent);
      cursor: pointer;
    }
    .checkbox-wrap label {
      margin: 0; cursor: pointer;
      font-size: 0.9rem; font-weight: 400; color: var(--fg);
      user-select: none;
    }
    .btn {
      width: 100%; margin-top: 0.5rem;
      padding: 1rem 1.5rem;
      font-size: 1rem; font-weight: 600; font-family: inherit;
      color: var(--bg); background: var(--accent);
      border: none; border-radius: 10px;
      cursor: pointer;
      transition: transform 0.15s, box-shadow 0.2s, background 0.2s;
      box-shadow: 0 4px 16px var(--accent-glow);
    }
    .btn:hover { background: var(--accent-dim); box-shadow: 0 6px 24px var(--accent-glow); }
    .btn:active { transform: scale(0.98); box-shadow: 0 2px 8px var(--accent-glow); }
    .btn:focus-visible { outline: 2px solid var(--accent); outline-offset: 2px; }
    .btn-danger {
      background: var(--error); box-shadow: 0 4px 16px var(--error-glow);
    }
    .btn-danger:hover { background: #cc0033; box-shadow: 0 6px 24px var(--error-glow); }
    .status-bar {
      display: flex; gap: 0.75rem; margin-bottom: 1.5rem;
      padding: 0.75rem 1rem;
      background: var(--bg); border: 1px solid var(--border);
      border-radius: 10px; font-size: 0.8rem;
    }
    .status-item { display: flex; align-items: center; gap: 0.4rem; color: var(--muted); }
    .status-dot {
      width: 8px; height: 8px; border-radius: 50%;
      background: var(--border); transition: background 0.3s, box-shadow 0.3s;
    }
    .status-dot.online { background: var(--success); box-shadow: 0 0 8px var(--success); }
    .status-dot.offline { background: var(--error); box-shadow: 0 0 8px var(--error); }
    .footer {
      margin-top: 1.5rem; text-align: center; font-size: 0.75rem; color: var(--muted);
    }
    .footer a { color: var(--accent); text-decoration: none; }
    .footer a:hover { text-decoration: underline; }
    .message {
      text-align: center; padding: 1.5rem 0;
      font-size: 1rem; line-height: 1.6;
    }
    .message.success { color: var(--success); }
    .message.error { color: var(--error); }
    .reset-link {
      color: var(--error); text-decoration: none; font-size: 0.85rem;
      border-bottom: 1px dashed var(--error); transition: color 0.2s, border-color 0.2s;
    }
    .reset-link:hover { color: #ff6688; border-bottom-color: #ff6688; }
    .reset-link:focus-visible { outline: 2px solid var(--error); outline-offset: 2px; border-radius: 2px; }
    @media (max-width: 480px) {
      .card { padding: 1.5rem 1.25rem; }
      h1 { font-size: 1.5rem; }
    }
)CSS";
}

String buildNeonPage(const String &title, const String &content, const String &extraHead = "") {
    String page = "<!doctype html><html lang=\"uk\"><head><meta charset=\"utf-8\">";
    page += "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">";
    page += "<title>" + title + "</title>";
    page += "<style>" + getNeonStyle() + "</style>";
    page += extraHead;
    page += "</head><body><div class=\"card\">";
    page += "<h1>Svitlobot</h1>";
    page += content;
    page += "<div class=\"footer\">Svitlobot v1.0 &nbsp;|&nbsp; <a href=\"https://github.com/smscat/svitlobot\" target=\"_blank\">GitHub</a></div>";
    page += "</div></body></html>";
    return page;
}

void sendValidationError() {
    addNoCacheHeader();
    String content = R"HTML(
    <p class="subtitle">Перевірте введені дані та спробуйте знову</p>
    <div class="message error">
      <p><strong>Помилка конфігурації</strong></p>
      <p>SSID має містити 1-32 символи, пароль — не більше 64 символів, URL пінгу — не більше 256 символів.</p>
      <p>URL має починатися з <code>http://</code> або <code>https://</code>.</p>
    </div>
    <form method="get" action="/">
      <button type="submit" class="btn">Повернутися до налаштувань</button>
    </form>
)HTML";
    server.send(400, "text/html; charset=utf-8", buildNeonPage("Помилка конфігурації", content));
}

void handleRoot() {
    String wifiStatusClass = "offline";
    String wifiStatusText = "WiFi: відключено";
    String reportStatusClass = "offline";
    String reportStatusText = "Пінг: вимкнено";

    if (WiFi.status() == WL_CONNECTED) {
        wifiStatusClass = "online";
        wifiStatusText = "WiFi: " + WiFi.localIP().toString();
    } else if (state == DeviceState::ConfigPortal) {
        wifiStatusClass = "online";
        wifiStatusText = "AP: " + WiFi.softAPIP().toString();
    }

    if (config.reportEnabled) {
        reportStatusClass = "online";
        reportStatusText = "Пінг: увімкнено";
    }

    String content = R"HTML(
    <p class="subtitle">Налаштуйте WiFi та точку пінгу для відправки статусів</p>

    <div class="status-bar">
      <div class="status-item">
        <span class="status-dot {{WIFI_STATUS_CLASS}}"></span>
        <span>{{WIFI_STATUS_TEXT}}</span>
      </div>
      <div class="status-item">
        <span class="status-dot {{REPORT_STATUS_CLASS}}"></span>
        <span>{{REPORT_STATUS_TEXT}}</span>
      </div>
    </div>

    <form method="post" action="/save">
      <div class="field">
        <label for="wifi_ssid">WiFi SSID</label>
        <div class="input-wrap">
          <input id="wifi_ssid" name="wifi_ssid" type="text" maxlength="32" required
                 value="{{WIFI_SSID}}" autocomplete="off">
        </div>
      </div>

      <div class="field">
        <label for="wifi_pass">Пароль WiFi</label>
        <div class="input-wrap">
          <input id="wifi_pass" name="wifi_pass" type="password" maxlength="64"
                 value="{{WIFI_PASS}}" autocomplete="current-password">
        </div>
      </div>

      <div class="field">
        <label for="ping_url">URL пінгу</label>
        <div class="input-wrap">
          <input id="ping_url" name="ping_url" type="url" maxlength="256" required
                 placeholder="http://api.svitlobot.in.ua/channelPing?channel_key=Ваш ключ"
                 value="{{PING_URL}}" autocomplete="off">
        </div>
      </div>

      <div class="field">
        <div class="checkbox-wrap">
          <input id="report_enabled" name="report_enabled" type="checkbox" {{REPORT_CHECKED}}>
          <label for="report_enabled">Відправляти статус кожні 60 секунд</label>
        </div>
      </div>

      <button type="submit" class="btn">Зберегти та перезавантажити</button>
    </form>

    <p style="margin-top: 1rem; text-align: center;">
      <a href="/reset" class="reset-link">Скинути налаштування</a>
    </p>
)HTML";

    content.replace("{{WIFI_SSID}}", htmlEscape(config.wifiSsid));
    content.replace("{{WIFI_PASS}}", htmlEscape(config.wifiPass));
    content.replace("{{PING_URL}}", htmlEscape(config.pingUrl));
    content.replace("{{REPORT_CHECKED}}", config.reportEnabled ? "checked" : "");
    content.replace("{{WIFI_STATUS_CLASS}}", wifiStatusClass);
    content.replace("{{WIFI_STATUS_TEXT}}", wifiStatusText);
    content.replace("{{REPORT_STATUS_CLASS}}", reportStatusClass);
    content.replace("{{REPORT_STATUS_TEXT}}", reportStatusText);

    addNoCacheHeader();
    server.send(200, "text/html; charset=utf-8", buildNeonPage("Svitlobot — Налаштування", content));
}

void handleSave() {
    if (!server.hasArg("wifi_ssid") || !server.hasArg("ping_url")) {
        logging::warn("Rejected configuration: required form fields are missing");
        sendValidationError();
        return;
    }

    AppConfig updated;
    updated.wifiSsid = server.arg("wifi_ssid");
    updated.wifiPass = server.arg("wifi_pass");
    updated.pingUrl = server.arg("ping_url");
    updated.reportEnabled = server.hasArg("report_enabled");

    if (!updated.isValid()) {
        logging::warn("Rejected invalid configuration");
        sendValidationError();
        return;
    }

    if (!updated.save()) {
        logging::error("Failed to save configuration to NVS");
        addNoCacheHeader();
        String content = R"HTML(
        <p class="subtitle">Сталася помилка при записі в пам'ять</p>
        <div class="message error">
          <p><strong>Помилка збереження</strong></p>
          <p>Конфігурацію не вдалося зберегти. Спробуйте знову.</p>
        </div>
        <form method="get" action="/">
          <button type="submit" class="btn">Повернутися до налаштувань</button>
        </form>
)HTML";
        server.send(500, "text/html; charset=utf-8", buildNeonPage("Помилка збереження", content));
        return;
    }

    config = updated;
    logging::info("Configuration saved; reporting is " +
                  String(config.reportEnabled ? "enabled" : "disabled"));

    addNoCacheHeader();
    String content = R"HTML(
    <p class="subtitle">Пристосування збережено, пристрій перезавантажується</p>
    <div class="message success">
      <p><strong>Конфігурацію збережено</strong></p>
      <p>Перезавантаження...</p>
    </div>
)HTML";
    server.send(200, "text/html; charset=utf-8", buildNeonPage("Перезавантаження", content));

    restartPending = true;
    restartAt = millis() + kRestartDelayMs;
}

void handleNotFound() {
    String location;
    if (WiFi.status() == WL_CONNECTED) {
        location = "http://" + WiFi.localIP().toString() + "/";
    } else {
        location = "http://" + WiFi.softAPIP().toString() + "/";
    }
    server.sendHeader("Location", location, true);
    server.send(302, "text/plain", "Redirecting to the Svitlobot configuration portal");
}

void handleResetConfirm() {
    addNoCacheHeader();
    String content = R"HTML(
    <p class="subtitle">Підтвердіть скидання налаштувань</p>
    <div class="message error">
      <p><strong>Увага!</strong></p>
      <p>Це видалить усі збережені налаштування:</p>
      <ul style="text-align: left; max-width: 300px; margin: 1rem auto;">
        <li>WiFi SSID та пароль</li>
        <li>URL пінгу (встановиться як заповнювач)</li>
        <li>Прапорець «Відправляти статус» (вимкнеться)</li>
      </ul>
      <p>Пристрій перезавантажиться та перейде в режим конфігурації.</p>
    </div>
    <form method="post" action="/reset">
      <button type="submit" class="btn btn-danger" style="margin-right: 0.5rem;">Так, скинути</button>
      <a href="/" class="btn" style="background: var(--border); box-shadow: none; text-decoration: none; color: var(--fg);">Скасувати</a>
    </form>
)HTML";
    server.send(200, "text/html; charset=utf-8", buildNeonPage("Підтвердження скидання", content));
}

void handleReset() {
    logging::warn("Reset requested via web interface; clearing configuration");
    
    AppConfig resetConfig;
    resetConfig.wifiSsid = "";
    resetConfig.wifiPass = "";
    resetConfig.pingUrl = kDefaultPingUrl;
    resetConfig.reportEnabled = false;

    if (!resetConfig.saveReset()) {
        logging::error("Failed to save reset configuration to NVS");
        addNoCacheHeader();
        String content = R"HTML(
        <p class="subtitle">Не вдалося скинути налаштування</p>
        <div class="message error">
          <p><strong>Помилка скидання</strong></p>
          <p>Не вдалося зберегти порожню конфігурацію. Спробуйте знову.</p>
        </div>
        <form method="get" action="/">
          <button type="submit" class="btn">Повернутися до налаштувань</button>
        </form>
)HTML";
        server.send(500, "text/html; charset=utf-8", buildNeonPage("Помилка скидання", content));
        return;
    }

    config = resetConfig;
    logging::info("Configuration reset to defaults");

    addNoCacheHeader();
    String content = R"HTML(
    <p class="subtitle">Налаштування скинуто до значень за замовчуванням</p>
    <div class="message success">
      <p><strong>Налаштування скинуто</strong></p>
      <p>WiFi очищено, URL пінгу встановлено як заповнювач, відправка вимкнена.</p>
      <p>Пристрій перезавантажиться для входу в режим конфігурації...</p>
    </div>
)HTML";
    server.send(200, "text/html; charset=utf-8", buildNeonPage("Налаштування скинуто", content));

    restartPending = true;
    restartAt = millis() + kRestartDelayMs;
}

void configureWebServer() {
    server.on("/", HTTP_GET, handleRoot);
    server.on("/save", HTTP_POST, handleSave);
    server.on("/reset", HTTP_GET, handleResetConfirm);
    server.on("/reset", HTTP_POST, handleReset);
    server.onNotFound(handleNotFound);
}

void enterErrorState() {
    state = DeviceState::Error;
    errorLedOn = false;
    setLed(false);
    lastErrorBlinkAt = millis();
    nextPortalRetryAt = millis() + kPortalRetryIntervalMs;
}

void startConfigPortal() {
    logging::info("Stopping station mode and starting configuration AP");
    restartPending = false;
    buttonLowSamples = 0;
    lastButtonSampleAt = millis();

    dnsServer.stop();
    server.stop();
    WiFi.setAutoReconnect(false);
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);
    WiFi.mode(WIFI_AP);

    // Open AP on channel 1. The Arduino SoftAP default beacon interval is 100 ms.
    if (!WiFi.softAP(kApSsid, nullptr, 1, false, 4)) {
        logging::error("Failed to start configuration AP");
        enterErrorState();
        return;
    }

    // SuperMini requires TX power to be configured after the interface starts.
    if (!WiFi.setTxPower(WIFI_POWER_8_5dBm)) {
        logging::warn("Failed to set SoftAP TX power to 8.5 dBm");
    } else {
        logging::debug("SoftAP TX power set to 8.5 dBm");
    }

    if (!dnsServer.start(kDnsPort, "*", WiFi.softAPIP())) {
        logging::warn("Captive DNS could not be started; the portal remains available by IP");
    }

    server.begin();
    state = DeviceState::ConfigPortal;
    setLed(true);
    logging::info("Configuration AP started: SSID=" + String(kApSsid) +
                  ", IP=" + WiFi.softAPIP().toString());
}

void startStation() {
    setLed(false);
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);
    WiFi.setHostname(kHostname);
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);

    logging::info("Connecting to WiFi SSID: " + config.wifiSsid);
    WiFi.begin(config.wifiSsid.c_str(), config.wifiPass.c_str());

    // This call must remain after WiFi.begin() on the ESP32-C3 SuperMini.
    if (!WiFi.setTxPower(WIFI_POWER_8_5dBm)) {
        logging::warn("Failed to set station TX power to 8.5 dBm");
    } else {
        logging::debug("Station TX power set to 8.5 dBm");
    }

    // Start web server in STA mode for configuration access
    server.begin();
    logging::info("Web server started in STA mode");

    connectionStartedAt = millis();
    lastWiFiStatus = WiFi.status();
    state = DeviceState::Connecting;
}

void monitorWiFi() {
    const wl_status_t currentStatus = WiFi.status();
    if (currentStatus == lastWiFiStatus) {
        return;
    }

    const wl_status_t previousStatus = lastWiFiStatus;
    lastWiFiStatus = currentStatus;

    if (currentStatus == WL_CONNECTED) {
        logging::info("WiFi connected, IP=" + WiFi.localIP().toString());
    } else if (previousStatus == WL_CONNECTED) {
        logging::warn("WiFi disconnected; automatic reconnect is enabled");
    } else {
        logging::debug("WiFi status changed from " + String(static_cast<int>(previousStatus)) +
                       " to " + String(static_cast<int>(currentStatus)));
    }
}

bool bootButtonLongPressed() {
    const uint32_t now = millis();
    if (now - lastButtonSampleAt < kButtonSampleIntervalMs) {
        return false;
    }
    lastButtonSampleAt = now;

    if (digitalRead(kBootButtonPin) == HIGH) {
        buttonLowSamples = 0;
        return false;
    }

    if (buttonLowSamples < kButtonLongPressSamples) {
        ++buttonLowSamples;
    }

    if (buttonLowSamples == kButtonLongPressSamples) {
        buttonLowSamples = 0;
        logging::warn("BOOT button held for five seconds; forcing configuration AP");
        return true;
    }

    return false;
}

void sendPing() {
    logging::info("Sending HTTP GET ping to " + config.pingUrl);

    HTTPClient http;
    http.setConnectTimeout(kHttpConnectTimeoutMs);
    http.setTimeout(kHttpResponseTimeoutMs);
    http.setUserAgent(kUserAgent);
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    http.setRedirectLimit(5);

#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 4
    // Core 4.x requires an explicit opt-out. Earlier cores accept any certificate
    // when HTTPClient creates its own secure client from a URL.
    http.setInsecure();
#endif

    if (!http.begin(config.pingUrl)) {
        logging::error("HTTP ping could not be initialized; check the configured URL");
        return;
    }

    const int statusCode = http.GET();
    if (statusCode < 0) {
        logging::error("HTTP ping failed: " + HTTPClient::errorToString(statusCode) +
                       " (" + String(statusCode) + ")");
    } else if (statusCode >= 400) {
        logging::warn("HTTP ping returned status " + String(statusCode));
    } else {
        logging::info("HTTP ping returned status " + String(statusCode));
    }

    http.end();
}

void servicePingSchedule(uint32_t now) {
    if (!config.reportEnabled || !timeReached(now, nextPingAt)) {
        return;
    }

    if (WiFi.status() == WL_CONNECTED) {
        sendPing();
    } else {
        logging::error("HTTP ping failed: WiFi is disconnected");
    }

    // Advance from the previous deadline rather than from completion time. Skip
    // missed slots after a long stall so the device never sends a burst of pings.
    do {
        nextPingAt += kPingIntervalMs;
    } while (timeReached(millis(), nextPingAt));
}

void serviceConfigPortal() {
    dnsServer.processNextRequest();
    server.handleClient();
}

void serviceErrorState(uint32_t now) {
    if (now - lastErrorBlinkAt >= kErrorBlinkIntervalMs) {
        lastErrorBlinkAt = now;
        errorLedOn = !errorLedOn;
        setLed(errorLedOn);
    }

    if (timeReached(now, nextPortalRetryAt)) {
        logging::info("Retrying configuration AP startup");
        startConfigPortal();
    }
}
}  // namespace

void setup() {
    Serial.begin(115200);
    pinMode(kLedPin, OUTPUT);
    pinMode(kBootButtonPin, INPUT_PULLUP);
    setLed(false);

    logging::info("Booting Svitlobot/1.0");
    logging::info("Reset reason: " + String(static_cast<int>(esp_reset_reason())));

    const bool configRead = config.load();
    if (!configRead) {
        logging::warn("NVS configuration is missing or unreadable; using defaults");
    }

    configureWebServer();

    if (digitalRead(kBootButtonPin) == LOW) {
        logging::warn("BOOT button is LOW at startup; forcing configuration AP");
        startConfigPortal();
        return;
    }

    // Start config AP only if WiFi password is empty (no credentials stored)
    if (config.wifiPass.isEmpty()) {
        logging::warn("No WiFi credentials stored; starting configuration AP");
        startConfigPortal();
        return;
    }

    startStation();
}

void loop() {
    const uint32_t now = millis();

    // Handle pending restart (from config save or reset) regardless of state
    if (restartPending && timeReached(now, restartAt)) {
        logging::info("Restarting to apply saved configuration");
        Serial.flush();
        ESP.restart();
    }

    if (state == DeviceState::ConfigPortal) {
        serviceConfigPortal();
        delay(1);
        return;
    }

    if (state == DeviceState::Error) {
        serviceErrorState(now);
        delay(10);
        return;
    }

    if (bootButtonLongPressed()) {
        startConfigPortal();
        delay(1);
        return;
    }

    // Handle web server in both Connecting and Running states
    server.handleClient();

    monitorWiFi();

    if (state == DeviceState::Connecting) {
        if (WiFi.status() == WL_CONNECTED) {
            state = DeviceState::Running;
            nextPingAt = now;
            logging::info(config.reportEnabled ? "Status reporting enabled"
                                               : "Status reporting disabled; WiFi remains connected");
        }
        // No timeout fallback to AP - keep retrying indefinitely
    } else if (state == DeviceState::Running) {
        servicePingSchedule(now);
    }

    delay(1);
}
