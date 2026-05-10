# ESP32-S3 RGB LED Web Server

> Control del LED WS2812 integrado vía Wi-Fi desde cualquier navegador.

---

## Descripción

Este proyecto convierte el ESP32-S3 en un servidor HTTP que expone un panel de control web para manejar el LED RGB WS2812 integrado. Desde cualquier dispositivo en la misma red Wi-Fi puedes cambiar el color, encender o apagar el LED, y usar presets rápidos, sin instalar ninguna app adicional.

---

## Requisitos de hardware

- Placa ESP32-S3 con LED WS2812 integrado (ej. ESP32-S3-DevKitC-1)
- Cable USB-C para programación
- Red Wi-Fi 2.4 GHz

---

## Librerías necesarias

| Librería | Autor | Cómo instalar |
|---|---|---|
| `FastLED` | Daniel Garcia | Gestor de librerías de Arduino IDE |
| `AsyncTCP` | ESP32Async | ZIP desde GitHub → [ESP32Async/AsyncTCP](https://github.com/ESP32Async/AsyncTCP/archive/refs/heads/master.zip) |
| `ESPAsyncWebServer` | ESP32Async | ZIP desde GitHub → [ESP32Async/ESPAsyncWebServer](https://github.com/ESP32Async/ESPAsyncWebServer/archive/refs/heads/master.zip) |

> **Nota:** `AsyncTCP` y `ESPAsyncWebServer` no siempre aparecen en el gestor de Arduino. Descarga los ZIP y agrégalos con **Sketch → Include Library → Add .ZIP Library...**

---

## Configuración

### 1. Credenciales Wi-Fi

Abre el archivo `.ino` y edita estas líneas:

```cpp
const char* SSID     = "TU_WIFI";
const char* PASSWORD = "TU_PASSWORD";
```

### 2. Pin del LED

El pin por defecto es el **48**, que corresponde al LED integrado del ESP32-S3-DevKitC-1.

| Placa | Pin | Tipo LED |
|---|---|---|
| ESP32-S3-DevKitC-1 | `48` | WS2812 |
| XIAO ESP32-S3 | `21` | WS2812 |
| Otra variante | `?` | Consulta el pinout de tu placa |

Para cambiarlo:

```cpp
#define LED_PIN  48   // <-- Cambia al pin de tu placa
```

### 3. Configuración de placa en Arduino IDE

- **Herramientas → Placa** → `ESP32S3 Dev Module`
- **Herramientas → Port** → puerto COM de tu ESP32
- **Herramientas → PSRAM** → `OPI PSRAM` (si tu módulo lo tiene)
- **Upload Speed** → `921600`

---

## Instalación

1. Instala las tres librerías indicadas arriba.
2. Edita `SSID` y `PASSWORD` con los datos de tu red.
3. Conecta el ESP32-S3 por USB.
4. Sube el sketch con el botón **Upload (→)**.
5. Abre el **Monitor Serial** a `115200` baudios.
6. Copia la IP que aparece:

```
Conectando a MiRed.....
✓ WiFi conectado!
IP: 192.168.1.105
Servidor HTTP iniciado.
Abre en tu navegador: http://192.168.1.105
```

7. Abre esa URL en cualquier navegador del mismo Wi-Fi.

---

## Panel de control web

La interfaz embebida incluye:

- **Sliders RGB** — ajuste individual de rojo, verde y azul (0–255)
- **Vista previa** del color en tiempo real con efecto glow
- **Código HEX** del color actual
- **Botón Aplicar** — envía el color al LED
- **Botón Apagar / Encender** — toggle sin perder el color guardado
- **8 presets** de colores rápidos: rojo, verde, azul, blanco, naranja, magenta, cyan, amarillo

---

## API HTTP

| Método | Ruta | Descripción | Respuesta |
|---|---|---|---|
| GET | `/` | Panel de control HTML | `200 OK` + HTML |
| GET | `/set?r=&g=&b=` | Cambia el color (valores 0–255) | `200 OK` / `400` |
| GET | `/toggle?state=` | `state=1` enciende, `state=0` apaga | `ON` / `OFF` |

**Ejemplos:**

```bash
# Poner el LED en verde
http://192.168.1.105/set?r=0&g=255&b=0

# Apagar el LED
http://192.168.1.105/toggle?state=0

# Encender el LED
http://192.168.1.105/toggle?state=1
```

---

## Solución de problemas

**`AsyncTCP.h` o `ESPAsyncWebServer.h` no encontrado**
Instala las librerías como ZIP desde GitHub (ver sección Librerías). No uses el gestor de Arduino para estas dos.

**`FastLED.h` no encontrado**
Instala FastLED desde el Gestor de librerías de Arduino IDE buscando `FastLED`.

**Se conecta al Wi-Fi pero no puedo abrir la IP**
- Verifica que tu dispositivo esté en la **misma red Wi-Fi** que el ESP32.
- Algunos routers bloquean el tráfico entre dispositivos (AP Isolation). Desactívalo en la configuración del router.
- Prueba deshabilitar temporalmente el firewall de Windows.

**El LED no enciende**
- Verifica que `LED_PIN` coincida con el pin real de tu placa.
- Prueba reducir el brillo: cambia `setBrightness(50)` a `setBrightness(20)`.

**No aparece la IP en el Monitor Serial**
- Revisa que el SSID y PASSWORD estén correctos (mayúsculas, sin espacios extras).
- El ESP32-S3 solo soporta **Wi-Fi 2.4 GHz**, no 5 GHz.

---

## Estructura del proyecto

```
esp32s3_rgb_server/
├── esp32s3_rgb_server.ino   ← Firmware + HTML embebido
└── README.md                ← Este archivo
```

---

## Licencia

Proyecto de uso libre para fines educativos y personales. Las librerías utilizadas (FastLED, AsyncTCP, ESPAsyncWebServer) tienen sus propias licencias open source.
