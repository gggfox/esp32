#ifndef WEBSERVER_H
#define WEBSERVER_H

#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>

// External server object for use in main loop
extern WebServer server;

// Function declarations
void initWebServer();
void handleWebServer();

#endif // WEBSERVER_H
