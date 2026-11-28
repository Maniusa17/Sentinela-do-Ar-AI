
#include <DHT.h>
#include <WiFi.h>
#include <PubSubClient.h>

// ======================================
// SENTINELA DO AR AI - IFSP CATANDUVA
// Firmware V1 - Integracao AWS MQTT
// ======================================

// Sensores
#define DHTPIN 4
#define DHTTYPE DHT22
#define MQ135_PIN 5

DHT dht(DHTPIN, DHTTYPE);

// Configuracao Wi-Fi
const char* ssid = "EU WIFI";
const char* password = "SUA SENHA";

// Configuracao AWS MQTT
const char* mqtt_server = "IP_DO_SERVIDOR_AWS";
const int mqtt_port = 1883;

const char* mqtt_topic = "sentinela/sensores";
const char* mqtt_client_id = "SentinelaESP32S3";

WiFiClient espClient;
PubSubClient client(espClient);

// Controle de tempo
unsigned long ultimaLeitura = 0;
unsigned long ultimaTentativaMQTT = 0;
unsigned long ultimaTentativaWiFi = 0;

const unsigned long intervalo = 5000;

// ======================================
// CONFIGURACAO INICIAL
// ======================================

void setup() {

  Serial.begin(115200);
  dht.begin();

  analogReadResolution(12);
  analogSetPinAttenuation(MQ135_PIN, ADC_11db);

  Serial.println("================================");
  Serial.println("     SENTINELA DO AR AI");
  Serial.println("     IFSP - Integracao AWS");
  Serial.println("================================");

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);

  Serial.println("Conectando ao Wi-Fi...");

  client.setServer(mqtt_server, mqtt_port);
  client.setBufferSize(512);
  client.setSocketTimeout(3);

  delay(2000);
}

// ======================================
// LOOP PRINCIPAL
// ======================================

void loop() {

  unsigned long agora = millis();

  // Reconexao Wi-Fi
  if (WiFi.status() != WL_CONNECTED) {

    if (agora - ultimaTentativaWiFi >= 10000) {

      ultimaTentativaWiFi = agora;

      Serial.println("Reconectando Wi-Fi...");
      WiFi.reconnect();
    }

  } else {

    // Reconexao MQTT
    if (!client.connected()) {

      if (agora - ultimaTentativaMQTT >= 5000) {

        ultimaTentativaMQTT = agora;

        Serial.println("Conectando ao MQTT AWS...");

        if (client.connect(mqtt_client_id)) {

          Serial.println("MQTT AWS conectado!");
          Serial.print("IP local: ");
          Serial.println(WiFi.localIP());

        } else {

          Serial.print("Falha MQTT. Codigo: ");
          Serial.println(client.state());
        }
      }
    }

    if (client.connected()) {
      client.loop();
    }
  }

  // Coleta a cada 5 segundos
  if (agora - ultimaLeitura >= intervalo) {

    ultimaLeitura = agora;

    float temperatura = dht.readTemperature();
    float umidade = dht.readHumidity();

    int mq135 = analogRead(MQ135_PIN);

    float tensaoGPIO =
      analogReadMilliVolts(MQ135_PIN) / 1000.0;

    float tensaoAO = tensaoGPIO * 3.22917;

    Serial.println("--------------------------------");

    if (isnan(temperatura) || isnan(umidade)) {

      Serial.println("Erro na leitura do DHT22");

    } else {

      Serial.printf(
        "Temperatura: %.2f C\n", temperatura);

      Serial.printf(
        "Umidade: %.2f %%\n", umidade);
    }

    Serial.printf("MQ-135 ADC: %d\n", mq135);

    Serial.printf(
      "Tensao GPIO 5: %.3f V\n", tensaoGPIO);

    Serial.printf(
      "Tensao AO estimada: %.3f V\n", tensaoAO);

    // Preparacao dos dados JSON
    char tempJSON[20];
    char umidJSON[20];

    if (isnan(temperatura)) {
      snprintf(tempJSON, sizeof(tempJSON), "null");
    } else {
      snprintf(tempJSON, sizeof(tempJSON),
               "%.2f", temperatura);
    }

    if (isnan(umidade)) {
      snprintf(umidJSON, sizeof(umidJSON), "null");
    } else {
      snprintf(umidJSON, sizeof(umidJSON),
               "%.2f", umidade);
    }

    char payload[300];

    snprintf(
      payload,
      sizeof(payload),
      "{\"dispositivo\":\"ESP32-S3\","
      "\"origem\":\"real\","
      "\"temperatura\":%s,"
      "\"umidade\":%s,"
      "\"mq135_adc\":%d,"
      "\"tensao_gpio\":%.3f,"
      "\"tensao_ao\":%.3f}",
      tempJSON,
      umidJSON,
      mq135,
      tensaoGPIO,
      tensaoAO
    );

    // Envio para AWS
    if (client.connected()) {

      if (client.publish(mqtt_topic, payload)) {

        Serial.println("Dados enviados via MQTT!");
        Serial.println(payload);

      } else {

        Serial.println("Falha na publicacao MQTT");
      }

    } else {

      Serial.println("MQTT desconectado.");
      Serial.println("Leitura mantida no monitor serial.");
    }
  }
}
