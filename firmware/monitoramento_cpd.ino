#include <WiFi.h>
#include <HTTPClient.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// --- Configurações de Rede ---
const char* ssid = "nome do wifi";
const char* password = "senha do wifi";

// --- Configurações do InfluxDB 2.8.0 ---
// URL atualizada com a Org: Supermercado
const char* serverUrl = "http://SEU_IP/api/v2/write?org=Supermercado&bucket=temperatura&precision=s";
const char* token = "Token SEU_TOKEN_AQUI";

// --- Configuração do Sensor ---
const int oneWireBus = 15; // Pino D15 do ESP32
OneWire oneWire(oneWireBus);
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(115200);
  
  WiFi.begin(ssid, password);
  Serial.print("Conectando ao WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Conectado!");

  sensors.begin();
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    
    sensors.requestTemperatures(); 
    float tempC = sensors.getTempCByIndex(0);

    if (tempC != DEVICE_DISCONNECTED_C) {
      HTTPClient http;
      
      http.begin(serverUrl);
      http.addHeader("Authorization", token);
      http.addHeader("Content-Type", "text/plain; charset=utf-8");

      // Payload no formato Line Protocol
      String httpRequestData = "temperatura,local=cpd valor=" + String(tempC, 2);
      
      int httpResponseCode = http.POST(httpRequestData);
      
      Serial.print("Temp CPD: ");
      Serial.print(tempC);
      Serial.print("°C | Status: ");
      Serial.println(httpResponseCode);

      // Se o erro persistir, o monitor serial dirá o motivo exato
      if (httpResponseCode != 204) {
        String payload = http.getString();
        Serial.println("Mensagem do InfluxDB: " + payload);
      }
      
      http.end();
    } else {
      Serial.println("Erro: Sensor não detectado no D15!");
    }
    
  } else {
    WiFi.begin(ssid, password);
  }

  delay(15000); // Envio a cada 15 segundos
}