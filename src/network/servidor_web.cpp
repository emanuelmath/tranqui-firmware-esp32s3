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
char g_breathToken[17] = {0};
char g_apPassword[13] = {0};

void generarCredenciales() {
  const uint32_t tokenA = esp_random();
  const uint32_t tokenB = esp_random();
  snprintf(g_breathToken, sizeof(g_breathToken), "%08lx%08lx",
           static_cast<unsigned long>(tokenA),
           static_cast<unsigned long>(tokenB));

  // Alfabeto de 32 símbolos: 5 bits aleatorios por carácter, sin caracteres ambiguos.
  static const char alfabeto[] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
  for (size_t i = 0; i < 12; ++i) {
    g_apPassword[i] = alfabeto[esp_random() & 0x1FU];
  }
  g_apPassword[12] = '\0';
}

String procesarPlantilla(const String& variable) {
  if (variable == "TOKEN") {
    return String(g_breathToken);
  }
  return String();
}

bool tokenValido(AsyncWebServerRequest* request) {
  // El cliente envía el token como parámetro de la URL en una solicitud POST.
  if (request == nullptr || !request->hasParam("token", false)) {
    return false;
  }
  const String recibido = request->getParam("token")->value();
  return recibido.equals(g_breathToken);
}
}  // namespace

void webIniciar() {
  generarCredenciales();

  WiFi.mode(WIFI_AP);
  WiFi.setSleep(false);  // Desactiva ahorro de energía para mantener baja latencia SSE.
  const bool apIniciado = WiFi.softAP(Config::WIFI_SSID, g_apPassword,
                                      Config::WIFI_CANAL, 0,
                                      Config::WIFI_MAX_CLIENTES);
  if (!apIniciado) {
    Serial.println("ERROR: no fue posible iniciar el punto de acceso WiFi.");
  }

  g_server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    // Esta versión instalada de ESPAsyncWebServer solo expone beginResponse()
    // con contenido String (3 argumentos); no dispone del overload PROGMEM
    // con AwsTemplateProcessor. Se conserva la página en Flash y se crea una
    // copia temporal para sustituir el token antes de crear la respuesta.
    String html;
    html.reserve(sizeof(PAGINA) + sizeof(g_breathToken));
    html = String(reinterpret_cast<const char*>(PAGINA));
    html.replace("%TOKEN%", g_breathToken);

    AsyncWebServerResponse* response =
        request->beginResponse(200, "text/html", html);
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

  // Las órdenes de control son POST y requieren un token aleatorio ligado a esta página.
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
  Serial.print("Red WiFi: ");
  Serial.println(Config::WIFI_SSID);
  Serial.print("Clave temporal (cambia en cada reinicio): ");
  Serial.println(g_apPassword);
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
