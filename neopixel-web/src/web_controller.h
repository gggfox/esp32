#ifndef WEB_CONTROLLER_H
#define WEB_CONTROLLER_H

#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>

// External server object for use in main loop
extern WebServer server;

// Function declarations
void initWebServer();
void handleWebServer();

#endif // WEB_CONTROLLER_H
