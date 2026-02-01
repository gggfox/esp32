#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include "web_controller.h"
#include "neopixel.h"
#include "config.h"

// Create WebServer object on port 80
WebServer server(WEB_SERVER_PORT);

// HTML page stored in program memory
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>NeoPixel Controller</title>
    <style>
        * {
            box-sizing: border-box;
            margin: 0;
            padding: 0;
        }
        body {
            font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, Oxygen, Ubuntu, sans-serif;
            background: linear-gradient(135deg, #1a1a2e 0%, #16213e 100%);
            min-height: 100vh;
            padding: 20px;
            color: #fff;
        }
        .container {
            max-width: 500px;
            margin: 0 auto;
        }
        h1 {
            text-align: center;
            margin-bottom: 10px;
            font-size: 1.8em;
            background: linear-gradient(90deg, #ff6b6b, #4ecdc4, #45b7d1, #96e6a1);
            -webkit-background-clip: text;
            -webkit-text-fill-color: transparent;
            background-clip: text;
        }
        .status {
            text-align: center;
            margin-bottom: 30px;
            padding: 15px;
            background: rgba(255,255,255,0.1);
            border-radius: 10px;
        }
        .status-label {
            font-size: 0.9em;
            color: #aaa;
            margin-bottom: 5px;
        }
        .current-effect {
            font-size: 1.4em;
            font-weight: bold;
            text-transform: capitalize;
            color: #4ecdc4;
        }
        .effects-grid {
            display: grid;
            grid-template-columns: repeat(2, 1fr);
            gap: 15px;
            margin-bottom: 20px;
        }
        .effect-btn {
            padding: 20px 15px;
            font-size: 1em;
            font-weight: 600;
            border: none;
            border-radius: 12px;
            cursor: pointer;
            transition: all 0.3s ease;
            text-transform: capitalize;
            color: #fff;
            position: relative;
            overflow: hidden;
        }
        .effect-btn::before {
            content: '';
            position: absolute;
            top: 0;
            left: -100%;
            width: 100%;
            height: 100%;
            background: linear-gradient(90deg, transparent, rgba(255,255,255,0.2), transparent);
            transition: left 0.5s ease;
        }
        .effect-btn:hover::before {
            left: 100%;
        }
        .effect-btn:active {
            transform: scale(0.95);
        }
        .effect-btn.active {
            box-shadow: 0 0 20px currentColor;
        }
        .btn-rainbow {
            background: linear-gradient(135deg, #ff6b6b, #feca57, #48dbfb, #ff9ff3, #54a0ff);
        }
        .btn-breathing {
            background: linear-gradient(135deg, #0066ff, #00ccff);
        }
        .btn-colorwipe {
            background: linear-gradient(135deg, #00b894, #00cec9);
        }
        .btn-pingpong {
            background: linear-gradient(135deg, #e74c3c, #c0392b);
        }
        .btn-red {
            background: linear-gradient(135deg, #ff4757, #ff6b81);
        }
        .btn-green {
            background: linear-gradient(135deg, #2ed573, #7bed9f);
        }
        .btn-blue {
            background: linear-gradient(135deg, #3742fa, #5352ed);
        }
        .btn-off {
            background: linear-gradient(135deg, #2f3542, #57606f);
        }
        .footer {
            text-align: center;
            margin-top: 30px;
            color: #666;
            font-size: 0.85em;
        }
        @media (max-width: 400px) {
            .effects-grid {
                grid-template-columns: 1fr;
            }
            .effect-btn {
                padding: 18px;
            }
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>NeoPixel Controller</h1>
        <div class="status">
            <div class="status-label">Current Effect</div>
            <div class="current-effect" id="currentEffect">Loading...</div>
        </div>
        <div class="effects-grid">
            <button class="effect-btn btn-rainbow" onclick="setEffect('rainbow')">Rainbow</button>
            <button class="effect-btn btn-breathing" onclick="setEffect('breathing')">Breathing</button>
            <button class="effect-btn btn-colorwipe" onclick="setEffect('colorwipe')">Color Wipe</button>
            <button class="effect-btn btn-pingpong" onclick="setEffect('pingpong')">Ping Pong</button>
            <button class="effect-btn btn-red" onclick="setEffect('red')">Solid Red</button>
            <button class="effect-btn btn-green" onclick="setEffect('green')">Solid Green</button>
            <button class="effect-btn btn-blue" onclick="setEffect('blue')">Solid Blue</button>
            <button class="effect-btn btn-off" onclick="setEffect('off')">Turn Off</button>
        </div>
        <div class="footer">
            ESP32 NeoPixel Web Controller
        </div>
    </div>
    <script>
        function setEffect(effect) {
            fetch('/api/effect?name=' + effect)
                .then(response => response.json())
                .then(data => {
                    updateCurrentEffect(data.effect);
                })
                .catch(error => {
                    console.error('Error:', error);
                });
        }
        
        function updateCurrentEffect(effect) {
            document.getElementById('currentEffect').textContent = effect;
            // Update active button
            document.querySelectorAll('.effect-btn').forEach(btn => {
                btn.classList.remove('active');
            });
            const activeBtn = document.querySelector('.btn-' + effect);
            if (activeBtn) {
                activeBtn.classList.add('active');
            }
        }
        
        function getCurrentEffect() {
            fetch('/api/status')
                .then(response => response.json())
                .then(data => {
                    updateCurrentEffect(data.effect);
                })
                .catch(error => {
                    console.error('Error:', error);
                });
        }
        
        // Get current effect on page load
        getCurrentEffect();
        
        // Poll for updates every 2 seconds (in case button changes effect)
        setInterval(getCurrentEffect, 2000);
    </script>
</body>
</html>
)rawliteral";

// Route handlers
void handleRoot() {
    server.send_P(200, "text/html", index_html);
}

void handleSetEffect() {
    if (server.hasArg("name")) {
        String effectName = server.arg("name");
        LedEffect effect = getEffectByName(effectName.c_str());
        setCurrentEffect(effect);
        
        String response = "{\"success\":true,\"effect\":\"" + String(getEffectName(effect)) + "\"}";
        server.send(200, "application/json", response);
    } else {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Missing effect name\"}");
    }
}

void handleStatus() {
    String response = "{\"effect\":\"" + String(getEffectName(getCurrentEffect())) + "\"}";
    server.send(200, "application/json", response);
}

void handleNotFound() {
    server.send(404, "text/plain", "Not Found");
}

void initWebServer() {
    Serial.println("[WebServer] Setting up routes...");
    
    // Set up routes
    server.on("/", HTTP_GET, handleRoot);
    server.on("/api/effect", HTTP_GET, handleSetEffect);
    server.on("/api/status", HTTP_GET, handleStatus);
    server.onNotFound(handleNotFound);
    
    Serial.println("[WebServer] Starting server...");
    server.begin();
    
    Serial.println("[WebServer] Server started!");
    Serial.print("[WebServer] Open http://");
    Serial.print(WiFi.localIP());
    Serial.println("/ in your browser");
    Serial.println();
}

void handleWebServer() {
    server.handleClient();
}
