/*
 * ESP32-S3 RGB LED Web Server
 * Controla el LED RGB integrado via Wi-Fi
 * 
 * El ESP32-S3-DevKitC-1 usa un LED WS2812 en el pin 48
 * Librería requerida: FastLED o Adafruit NeoPixel
 * 
 * Instalar en Arduino IDE:
 *   - "FastLED" by Daniel Garcia
 *   - "ESPAsyncWebServer" by ESP32
 *   - "AsyncTCP" by dvarrel
 */

#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <FastLED.h>

// ─── CONFIGURACIÓN ────────────────────────────────────────────────
const char* SSID     = "Mayoral";       // <-- Cambia esto
const char* PASSWORD = "14728596";  // <-- Cambia esto

#define LED_PIN    48   // Pin del LED WS2812 en ESP32-S3-DevKitC-1
#define NUM_LEDS   1
#define LED_TYPE   WS2812
#define COLOR_ORDER GRB

// ─── VARIABLES GLOBALES ───────────────────────────────────────────
CRGB leds[NUM_LEDS];
AsyncWebServer server(80);

uint8_t r = 0, g = 0, b = 0;
bool ledOn = true;

// ─── PÁGINA WEB (HTML embebido) ───────────────────────────────────
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>ESP32-S3 RGB Control</title>
  <style>
    @import url('https://fonts.googleapis.com/css2?family=Orbitron:wght@400;700;900&family=Share+Tech+Mono&display=swap');

    :root {
      --bg: #080c10;
      --panel: #0d1117;
      --border: #1e2d3d;
      --accent: #00d4ff;
      --text: #c9d1d9;
      --dim: #556070;
    }

    * { margin: 0; padding: 0; box-sizing: border-box; }

    body {
      background: var(--bg);
      color: var(--text);
      font-family: 'Share Tech Mono', monospace;
      min-height: 100vh;
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      padding: 20px;
      background-image:
        radial-gradient(ellipse at 20% 20%, rgba(0,212,255,0.04) 0%, transparent 50%),
        radial-gradient(ellipse at 80% 80%, rgba(0,212,255,0.04) 0%, transparent 50%);
    }

    h1 {
      font-family: 'Orbitron', monospace;
      font-weight: 900;
      font-size: clamp(1.1rem, 4vw, 1.8rem);
      letter-spacing: 0.2em;
      color: var(--accent);
      text-transform: uppercase;
      margin-bottom: 4px;
      text-shadow: 0 0 20px rgba(0,212,255,0.4);
    }

    .subtitle {
      font-size: 0.75rem;
      color: var(--dim);
      letter-spacing: 0.15em;
      margin-bottom: 32px;
    }

    .card {
      background: var(--panel);
      border: 1px solid var(--border);
      border-radius: 12px;
      padding: 32px;
      width: 100%;
      max-width: 420px;
      display: flex;
      flex-direction: column;
      gap: 24px;
    }

    /* Preview del color */
    .preview-wrap {
      display: flex;
      align-items: center;
      gap: 20px;
    }

    #colorPreview {
      width: 80px;
      height: 80px;
      border-radius: 50%;
      border: 2px solid var(--border);
      background: rgb(0,0,0);
      transition: background 0.2s, box-shadow 0.2s;
      flex-shrink: 0;
    }

    .preview-info {
      display: flex;
      flex-direction: column;
      gap: 6px;
    }

    .hex-label {
      font-family: 'Orbitron', monospace;
      font-size: 1.4rem;
      font-weight: 700;
      color: var(--accent);
      letter-spacing: 0.1em;
    }

    .rgb-label {
      font-size: 0.75rem;
      color: var(--dim);
    }

    /* Sliders */
    .sliders { display: flex; flex-direction: column; gap: 14px; }

    .slider-row {
      display: flex;
      align-items: center;
      gap: 12px;
    }

    .ch-label {
      font-family: 'Orbitron', monospace;
      font-weight: 700;
      font-size: 0.8rem;
      width: 16px;
      flex-shrink: 0;
    }
    .ch-label.R { color: #ff4d6d; }
    .ch-label.G { color: #39d353; }
    .ch-label.B { color: #58a6ff; }

    input[type=range] {
      -webkit-appearance: none;
      flex: 1;
      height: 6px;
      border-radius: 3px;
      outline: none;
      cursor: pointer;
    }
    input[type=range].rSlider { background: linear-gradient(to right, #2a0010, #ff4d6d); }
    input[type=range].gSlider { background: linear-gradient(to right, #001a08, #39d353); }
    input[type=range].bSlider { background: linear-gradient(to right, #001030, #58a6ff); }

    input[type=range]::-webkit-slider-thumb {
      -webkit-appearance: none;
      width: 18px; height: 18px;
      border-radius: 50%;
      background: #fff;
      border: 2px solid var(--accent);
      box-shadow: 0 0 8px rgba(0,212,255,0.5);
    }

    .val-box {
      font-family: 'Orbitron', monospace;
      font-size: 0.75rem;
      color: var(--text);
      width: 32px;
      text-align: right;
      flex-shrink: 0;
    }

    /* Botones */
    .buttons { display: flex; gap: 12px; }

    button {
      flex: 1;
      padding: 12px;
      border: none;
      border-radius: 8px;
      font-family: 'Orbitron', monospace;
      font-size: 0.75rem;
      font-weight: 700;
      letter-spacing: 0.1em;
      cursor: pointer;
      transition: all 0.15s;
      text-transform: uppercase;
    }

    #applyBtn {
      background: var(--accent);
      color: #000;
    }
    #applyBtn:hover { box-shadow: 0 0 20px rgba(0,212,255,0.5); transform: translateY(-1px); }
    #applyBtn:active { transform: translateY(0); }

    #toggleBtn {
      background: transparent;
      color: var(--text);
      border: 1px solid var(--border);
    }
    #toggleBtn:hover { border-color: var(--accent); color: var(--accent); }

    /* Presets */
    .presets-label {
      font-size: 0.7rem;
      color: var(--dim);
      letter-spacing: 0.15em;
      text-transform: uppercase;
      margin-bottom: 8px;
    }

    .presets {
      display: flex;
      gap: 8px;
      flex-wrap: wrap;
    }

    .preset-dot {
      width: 32px; height: 32px;
      border-radius: 50%;
      border: 2px solid transparent;
      cursor: pointer;
      transition: transform 0.15s, border-color 0.15s;
    }
    .preset-dot:hover { transform: scale(1.15); border-color: rgba(255,255,255,0.4); }

    /* Status */
    .status {
      font-size: 0.7rem;
      color: var(--dim);
      text-align: center;
      min-height: 16px;
    }
    .status.ok { color: #39d353; }
    .status.err { color: #ff4d6d; }
  </style>
</head>
<body>
  <h1>RGB Control</h1>
  <p class="subtitle">ESP32-S3 &bull; LED WS2812</p>

  <div class="card">
    <!-- Preview -->
    <div class="preview-wrap">
      <div id="colorPreview"></div>
      <div class="preview-info">
        <div class="hex-label" id="hexLabel">#000000</div>
        <div class="rgb-label" id="rgbLabel">R:0 G:0 B:0</div>
      </div>
    </div>

    <!-- Sliders -->
    <div class="sliders">
      <div class="slider-row">
        <span class="ch-label R">R</span>
        <input type="range" min="0" max="255" value="0" id="rSlider" class="rSlider" oninput="updatePreview()">
        <span class="val-box" id="rVal">0</span>
      </div>
      <div class="slider-row">
        <span class="ch-label G">G</span>
        <input type="range" min="0" max="255" value="0" id="gSlider" class="gSlider" oninput="updatePreview()">
        <span class="val-box" id="gVal">0</span>
      </div>
      <div class="slider-row">
        <span class="ch-label B">B</span>
        <input type="range" min="0" max="255" value="0" id="bSlider" class="bSlider" oninput="updatePreview()">
        <span class="val-box" id="bVal">0</span>
      </div>
    </div>

    <!-- Botones -->
    <div class="buttons">
      <button id="applyBtn" onclick="sendColor()">Aplicar</button>
      <button id="toggleBtn" onclick="toggleLed()">Apagar</button>
    </div>

    <!-- Presets -->
    <div>
      <div class="presets-label">Colores rápidos</div>
      <div class="presets">
        <div class="preset-dot" style="background:#ff0000" onclick="setPreset(255,0,0)" title="Rojo"></div>
        <div class="preset-dot" style="background:#00ff00" onclick="setPreset(0,255,0)" title="Verde"></div>
        <div class="preset-dot" style="background:#0000ff" onclick="setPreset(0,0,255)" title="Azul"></div>
        <div class="preset-dot" style="background:#ffffff" onclick="setPreset(255,255,255)" title="Blanco"></div>
        <div class="preset-dot" style="background:#ff8800" onclick="setPreset(255,136,0)" title="Naranja"></div>
        <div class="preset-dot" style="background:#ff00ff" onclick="setPreset(255,0,255)" title="Magenta"></div>
        <div class="preset-dot" style="background:#00ffff" onclick="setPreset(0,255,255)" title="Cyan"></div>
        <div class="preset-dot" style="background:#ffff00" onclick="setPreset(255,255,0)" title="Amarillo"></div>
      </div>
    </div>

    <div class="status" id="status">Listo</div>
  </div>

  <script>
    let ledOn = true;

    function toHex(v) { return v.toString(16).padStart(2,'0').toUpperCase(); }

    function updatePreview() {
      const r = +document.getElementById('rSlider').value;
      const g = +document.getElementById('gSlider').value;
      const b = +document.getElementById('bSlider').value;
      document.getElementById('rVal').textContent = r;
      document.getElementById('gVal').textContent = g;
      document.getElementById('bVal').textContent = b;
      const hex = `#${toHex(r)}${toHex(g)}${toHex(b)}`;
      document.getElementById('hexLabel').textContent = hex;
      document.getElementById('rgbLabel').textContent = `R:${r} G:${g} B:${b}`;
      const glow = r||g||b ? `0 0 30px rgba(${r},${g},${b},0.7)` : 'none';
      document.getElementById('colorPreview').style.cssText =
        `background:rgb(${r},${g},${b}); box-shadow:${glow}`;
    }

    function setPreset(r, g, b) {
      document.getElementById('rSlider').value = r;
      document.getElementById('gSlider').value = g;
      document.getElementById('bSlider').value = b;
      updatePreview();
      sendColor();
    }

    function sendColor() {
      const r = document.getElementById('rSlider').value;
      const g = document.getElementById('gSlider').value;
      const b = document.getElementById('bSlider').value;
      setStatus('Enviando...', '');
      fetch(`/set?r=${r}&g=${g}&b=${b}`)
        .then(res => res.text())
        .then(() => setStatus('Color aplicado ✓', 'ok'))
        .catch(() => setStatus('Error de conexión', 'err'));
    }

    function toggleLed() {
      ledOn = !ledOn;
      setStatus('Enviando...', '');
      fetch(`/toggle?state=${ledOn ? 1 : 0}`)
        .then(res => res.text())
        .then(() => {
          document.getElementById('toggleBtn').textContent = ledOn ? 'Apagar' : 'Encender';
          setStatus(ledOn ? 'LED encendido' : 'LED apagado', 'ok');
        })
        .catch(() => setStatus('Error de conexión', 'err'));
    }

    function setStatus(msg, cls) {
      const el = document.getElementById('status');
      el.textContent = msg;
      el.className = 'status ' + cls;
    }

    updatePreview();
  </script>
</body>
</html>
)rawliteral";

// ─── SETUP ────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);

  // Inicializar LED
  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(50);
  leds[0] = CRGB::Black;
  FastLED.show();

  // Conectar WiFi
  Serial.printf("Conectando a %s", SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASSWORD);

  int intentos = 0;
  while (WiFi.status() != WL_CONNECTED && intentos < 30) {
    delay(500);
    Serial.print(".");
    intentos++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✓ WiFi conectado!");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n✗ No se pudo conectar al WiFi. Verifica las credenciales.");
  }

  // Rutas del servidor
  server.on("/", HTTP_GET, [](AsyncWebServerRequest* req) {
    req->send_P(200, "text/html", index_html);
  });

  // GET /set?r=255&g=0&b=128
  server.on("/set", HTTP_GET, [](AsyncWebServerRequest* req) {
    if (req->hasParam("r") && req->hasParam("g") && req->hasParam("b")) {
      r = constrain(req->getParam("r")->value().toInt(), 0, 255);
      g = constrain(req->getParam("g")->value().toInt(), 0, 255);
      b = constrain(req->getParam("b")->value().toInt(), 0, 255);
      if (ledOn) {
        leds[0] = CRGB(r, g, b);
        FastLED.show();
      }
      Serial.printf("Color: R=%d G=%d B=%d\n", r, g, b);
      req->send(200, "text/plain", "OK");
    } else {
      req->send(400, "text/plain", "Faltan parámetros r, g, b");
    }
  });

  // GET /toggle?state=0|1
  server.on("/toggle", HTTP_GET, [](AsyncWebServerRequest* req) {
    if (req->hasParam("state")) {
      ledOn = req->getParam("state")->value().toInt() == 1;
      leds[0] = ledOn ? CRGB(r, g, b) : CRGB::Black;
      FastLED.show();
      Serial.printf("LED: %s\n", ledOn ? "ON" : "OFF");
      req->send(200, "text/plain", ledOn ? "ON" : "OFF");
    } else {
      req->send(400, "text/plain", "Falta parámetro state");
    }
  });

  server.begin();
  Serial.println("Servidor HTTP iniciado.");
  Serial.print("Abre en tu navegador: http://");
  Serial.println(WiFi.localIP());
}

// ─── LOOP ─────────────────────────────────────────────────────────
void loop() {
  // El servidor AsyncWebServer no necesita nada en loop()
  delay(10);
}
