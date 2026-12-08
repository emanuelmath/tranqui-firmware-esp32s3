#include "servidor_web.h"
#include "pagina_web.h"
#include "../config/hardware_config.h"
#include "../device/respiracion_448.h"
#include "../protocol/json_telemetria.h"
#include "../sync/estado_compartido.h"
#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <WiFi.h>
#include <stdio.h>

namespace {
AsyncWebServer   g_server(80);
AsyncEventSource g_events("/events");
}  // namespace

void webIniciar() {
  WiFi.mode(WIFI_AP);
  WiFi.setSleep(false);  // Desactiva ahorro de energía para mantener baja latencia SSE.
  const bool apIniciado = WiFi.softAP(Config::WIFI_SSID, Config::WIFI_PASS,
                                      Config::WIFI_CANAL, 0,
                                      Config::WIFI_MAX_CLIENTES);
  if (!apIniciado) {
    // No se requieren credenciales ni datos de diagnóstico por Monitor Serie.
    return;
  }

  g_server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    // La página no necesita secretos dinámicos: se sirve sin tokens.
    AsyncWebServerResponse* response =
        request->beginResponse(200, "text/html",
                               String(reinterpret_cast<const char*>(PAGINA)));
    if (response == nullptr) {
      request->send(500, "text/plain", "No fue posible cargar el dashboard");
      return;
    }
    response->addHeader("Cache-Control", "no-store, max-age=0");
    response->addHeader("X-Content-Type-Options", "nosniff");
    request->send(response);
  });

  g_server.on("/api", HTTP_GET, [](AsyncWebServerRequest* request) {
    char buffer[400];
    if (serializarTelemetriaJson(buffer, sizeof(buffer), leerTelemetria(), nullptr, 0)) {
      AsyncWebServerResponse* response = request->beginResponse(200, "application/json", buffer);
      response->addHeader("Cache-Control", "no-store");
      request->send(response);
    } else {
      request->send(500, "application/json", "{\"ok\":false}");
    }
  });

  // El acceso al control queda limitado a los clientes conectados al AP local.
  g_server.on("/api/breath/start", HTTP_POST, [](AsyncWebServerRequest* request) {
    respiracionIniciar();
    request->send(202, "application/json", "{\"ok\":true}");
  });

  g_server.on("/api/breath/stop", HTTP_POST, [](AsyncWebServerRequest* request) {
    respiracionDetener();
    request->send(202, "application/json", "{\"ok\":true}");
  });

  g_server.onNotFound([](AsyncWebServerRequest* request) {
    request->send(404, "text/plain", "No encontrado");
  });

  g_server.addHandler(&g_events);
  g_server.begin();

}

void webEnviarEventos() {
  if (g_events.count() == 0) {
    return;
  }

  int16_t wave[24];
  const size_t count = ondaDrain(wave, 24);
  char buffer[512];
  if (serializarTelemetriaJson(buffer, sizeof(buffer), leerTelemetria(), wave, count)) {
    g_events.send(buffer, nullptr, millis());
  }
}
