#include "servidor_web.h"
#include "pagina_web.h"
#include "../config/hardware_config.h"
#include "../protocol/json_telemetria.h"
#include "../sync/estado_compartido.h"
#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <WiFi.h>

namespace {
AsyncWebServer   g_server(80);
AsyncEventSource g_events("/events");
}  // namespace

void webIniciar() {
  WiFi.mode(WIFI_AP);
  WiFi.setSleep(false);  // Desactiva ahorro de energía para mantener baja latencia SSE.
  WiFi.softAP(Config::WIFI_SSID, Config::WIFI_PASS, Config::WIFI_CANAL, 0,
              Config::WIFI_MAX_CLIENTES);

  g_server.on("/", HTTP_GET, [](AsyncWebServerRequest* r) {
    r->send_P(200, "text/html", PAGINA);
  });

  g_server.on("/api", HTTP_GET, [](AsyncWebServerRequest* r) {
    char b[300];
    if (serializarTelemetriaJson(b, sizeof(b), leerTelemetria(), nullptr, 0)) {
      r->send(200, "application/json", b);
    } else {
      r->send(500);
    }
  });

  g_server.onNotFound([](AsyncWebServerRequest* r) {
    r->send(404, "text/plain", "No encontrado");
  });

  g_server.addHandler(&g_events);
  g_server.begin();

  Serial.print("Dashboard: http://");
  Serial.println(WiFi.softAPIP());
}

void webEnviarEventos() {
  int16_t      w[24];
  const size_t nw = ondaDrain(w, 24);
  if (g_events.count() == 0) {
    return;
  }
  char buf[400];
  if (serializarTelemetriaJson(buf, sizeof(buf), leerTelemetria(), w, nw)) {
    g_events.send(buf, nullptr, millis());
  }
}
