#include <WiFi.h>
#include <WebServer.h>
#include <esp_wifi.h>

// -----------------------------------------------------------------------------
// User configuration
// -----------------------------------------------------------------------------
const char* WIFI_SSID = "ESP32_SMART_NETWORK";
const char* WIFI_PASSWORD = "ChangeThis123";  // WPA2 password: 8+ characters

constexpr uint8_t WIFI_CHANNEL = 6;
constexpr uint8_t MAX_CLIENTS = 8;

IPAddress localIP(192, 168, 4, 1);
IPAddress gateway(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

WebServer server(80);

String makeDashboard() {
  return R"HTML(
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width,initial-scale=1">
  <title>ESP32 Smart Hotspot</title>
  <style>
    :root { color-scheme: dark; }
    body { margin:0; padding:24px; font-family:Arial,sans-serif;
           background:#101827; color:#f8fafc; }
    main { max-width:520px; margin:40px auto; }
    .card { background:#1e293b; padding:24px; border-radius:16px; }
    .muted { color:#aab7c8; }
    .count { font-size:48px; font-weight:700; margin:12px 0; }
    button { border:0; border-radius:8px; padding:11px 16px;
             background:#16a34a; color:white; cursor:pointer; }
    code { color:#86efac; }
  </style>
</head>
<body>
<main>
  <h1>ESP32 Smart Hotspot</h1>
  <section class="card">
    <p class="muted">Access point status</p>
    <h2>Hotspot running</h2>
    <p>Network: <code id="ssid">Loading...</code></p>
    <p>Gateway: <code id="ip">192.168.4.1</code></p>
    <p class="muted">Connected devices</p>
    <div class="count" id="count">--</div>
    <button type="button" onclick="refreshStatus()">Refresh</button>
    <p class="muted" id="updated"></p>
  </section>
</main>
<script>
async function refreshStatus() {
  try {
    const response = await fetch('/api/devices', {cache: 'no-store'});
    if (!response.ok) throw new Error('HTTP ' + response.status);
    const data = await response.json();
    document.getElementById('ssid').textContent = data.ssid;
    document.getElementById('ip').textContent = data.ip;
    document.getElementById('count').textContent = data.connected_devices;
    document.getElementById('updated').textContent =
      'Updated: ' + new Date().toLocaleTimeString();
  } catch (error) {
    document.getElementById('updated').textContent = 'Unable to read status.';
  }
}
refreshStatus();
setInterval(refreshStatus, 5000);
</script>
</body>
</html>
)HTML";
}

void handleRoot() {
  server.send(200, "text/html; charset=utf-8", makeDashboard());
}

void handleDevices() {
  wifi_sta_list_t stationList = {};
  esp_err_t result = esp_wifi_ap_get_sta_list(&stationList);

  if (result != ESP_OK) {
    server.send(500, "application/json",
                "{\"error\":\"Unable to read station list\"}");
    return;
  }

  String json = "{";
  json += "\"connected_devices\":" + String(stationList.num) + ",";
  json += "\"ssid\":\"" + String(WIFI_SSID) + "\",";
  json += "\"ip\":\"" + WiFi.softAPIP().toString() + "\"";
  json += "}";

  server.send(200, "application/json; charset=utf-8", json);
}

void setup() {
  Serial.begin(115200);
  delay(300);

  if (strlen(WIFI_PASSWORD) < 8) {
    Serial.println("ERROR: Wi-Fi password must contain at least 8 characters.");
    while (true) delay(1000);
  }

  WiFi.mode(WIFI_AP);

  if (!WiFi.softAPConfig(localIP, gateway, subnet)) {
    Serial.println("ERROR: Failed to configure access point IP.");
    while (true) delay(1000);
  }

  if (!WiFi.softAP(WIFI_SSID, WIFI_PASSWORD, WIFI_CHANNEL, false, MAX_CLIENTS)) {
    Serial.println("ERROR: Failed to start Wi-Fi access point.");
    while (true) delay(1000);
  }

  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/devices", HTTP_GET, handleDevices);
  server.onNotFound([]() {
    server.send(404, "text/plain; charset=utf-8", "Not found");
  });
  server.begin();

  Serial.println();
  Serial.println("ESP32 Smart Hotspot started.");
  Serial.print("SSID: ");
  Serial.println(WIFI_SSID);
  Serial.print("Dashboard: http://");
  Serial.println(WiFi.softAPIP());
  Serial.println("Serial Monitor: 115200 baud");
}

void loop() {
  server.handleClient();
}
