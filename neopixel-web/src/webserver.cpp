#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include "webserver.h"
#include "neopixel.h"
#include "config.h"

// Create WebServer object on port 80
WebServer server(WEB_SERVER_PORT);

// CORS helper function - adds headers to allow cross-origin requests
void setCorsHeaders() {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

// Handle CORS preflight OPTIONS requests
void handleCors() {
    setCorsHeaders();
    server.send(204);
}

// Route handlers

// GET / - API info endpoint
void handleApiInfo() {
    setCorsHeaders();
    String response = "{"
        "\"name\":\"NeoPixel Controller\","
        "\"version\":\"1.0\","
        "\"endpoints\":[\"/api/status\",\"/api/effect\",\"/api/effects\"]"
    "}";
    server.send(200, "application/json", response);
}

// GET /api/effects - List all available effects
void handleListEffects() {
    setCorsHeaders();
    String response = "{\"effects\":[";
    
    for (int i = 0; i < EFFECT_COUNT; i++) {
        if (i > 0) response += ",";
        response += "\"";
        response += getEffectName((LedEffect)i);
        response += "\"";
    }
    
    response += "]}";
    server.send(200, "application/json", response);
}

// GET /api/effect?name=<effect> - Set the current effect
void handleSetEffect() {
    setCorsHeaders();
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

// GET /api/status - Get current status with effect, brightness, and LED count
void handleStatus() {
    setCorsHeaders();
    String response = "{"
        "\"effect\":\"" + String(getEffectName(getCurrentEffect())) + "\","
        "\"brightness\":" + String(BRIGHTNESS) + ","
        "\"led_count\":" + String(NUM_LEDS) +
    "}";
    server.send(200, "application/json", response);
}

// 404 handler
void handleNotFound() {
    setCorsHeaders();
    server.send(404, "application/json", "{\"error\":\"Not Found\"}");
}

void initWebServer() {
    Serial.println("[WebServer] Setting up API routes...");
    
    // Root returns API info
    server.on("/", HTTP_GET, handleApiInfo);
    server.on("/", HTTP_OPTIONS, handleCors);
    
    // API endpoints with CORS support
    server.on("/api/status", HTTP_GET, handleStatus);
    server.on("/api/status", HTTP_OPTIONS, handleCors);
    
    server.on("/api/effect", HTTP_GET, handleSetEffect);
    server.on("/api/effect", HTTP_OPTIONS, handleCors);
    
    server.on("/api/effects", HTTP_GET, handleListEffects);
    server.on("/api/effects", HTTP_OPTIONS, handleCors);
    
    server.onNotFound(handleNotFound);
    
    Serial.println("[WebServer] Starting server...");
    server.begin();
    
    Serial.println("[WebServer] API server started!");
    Serial.print("[WebServer] API endpoint: http://");
    Serial.print(WiFi.localIP());
    Serial.println("/");
    Serial.println("[WebServer] Available endpoints:");
    Serial.println("  GET /           - API info");
    Serial.println("  GET /api/status - Current status");
    Serial.println("  GET /api/effect?name=<effect> - Set effect");
    Serial.println("  GET /api/effects - List all effects");
    Serial.println();
}

void handleWebServer() {
    server.handleClient();
}
