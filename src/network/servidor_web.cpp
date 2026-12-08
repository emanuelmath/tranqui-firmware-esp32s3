#include "servidor_web.h"
#include "pagina_web.h"
#include "../config/hardware_config.h"
#include "../device/respiracion_448.h"
#include "../protocol/json_telemetria.h"
#include "../sync/estado_compartido.h"
#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <WiFi.h>
#include <esp_system.h>
#include <stdio.h>

namespace {
AsyncWebServer   g_server(80);
AsyncEventSource g_events("/events");
char g_breathToken[9] = {0};

String procesarPlantilla(const String& variable) {
  if (variable == "BREATH_TOKEN") {
    return String(g_breathToken);
  }
  return String();
}

bool tokenValido(AsyncWebServerRequest* request) {
  if (request == nullptr || !request->hasParam("token")) {
    return false;
  }
  const String recibido = request->getParam("token")->value();
  return recibido.equals(g_breathToken);
}
}  // namespace

void webIniciar() {
  const uint32_t token = esp_random();
  snprintf(g_breathToken, sizeof(g_breathToken), "%08lx",
           static_cast<unsigned long>(token));

  WiFi.mode(WIFI_AP);
  WiFi.setSleep(false);  // Desactiva ahorro de energía para mantener baja latencia SSE.
  const bool apIniciado = WiFi.softAP(Config::WIFI_SSID, Config::WIFI_PASS,
                                      Config::WIFI_CANAL, 0,
                                      Config::WIFI_MAX_CLIENTES);
  if (!apIniciado) {
    Serial.println("ERROR: no fue posible iniciar el punto de acceso WiFi.");
  }

  g_server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    AsyncWebServerResponse* response =
        request->beginResponse_P(200, "text/html", PAGINA, procesarPlantilla);
    response->addHeader("Cache-Control", "no-store, max-age=0");
    request->send(response);
  });

  g_server.on("/api", HTTP_GET, [](AsyncWebServerRequest* request) {
    char buffer[400];
    if (serializarTelemetriaJson(buffer, sizeof(buffer), leerTelemetria(), nullptr, 0)) {
      request->send(200, "application/json", buffer);
    } else {
      request->send(500, "application/json", "{\"ok\":false}");
    }
  });

  // Las órdenes que cambian el estado son POST y requieren el token aleatorio
  // insertado en la página de esta sesión. No se acepta un GET para activar actuadores.
  g_server.on("/api/breath/start", HTTP_POST, [](AsyncWebServerRequest* request) {
    if (!tokenValido(request)) {
      request->send(403, "application/json", "{\"ok\":false,\"error\":\"forbidden\"}");
      return;
    }
    respiracionIniciar();
    request->send(202, "application/json", "{\"ok\":true}");
  });

  g_server.on("/api/breath/stop", HTTP_POST, [](AsyncWebServerRequest* request) {
    if (!tokenValido(request)) {
      request->send(403, "application/json", "{\"ok\":false,\"error\":\"forbidden\"}");
      return;
    }
    respiracionDetener();
    request->send(202, "application/json", "{\"ok\":true}");
  });

  g_server.onNotFound([](AsyncWebServerRequest* request) {
    request->send(404, "text/plain", "No encontrado");
  });

  g_server.addHandler(&g_events);
  g_server.begin();

  Serial.print("Dashboard: http://");
  Serial.println(WiFi.softAPIP());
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
