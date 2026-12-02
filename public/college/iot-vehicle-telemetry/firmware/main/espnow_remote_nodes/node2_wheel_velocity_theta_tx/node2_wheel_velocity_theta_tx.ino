/*
 * NODE 2 EMISOR - Sensor Hall Magnético de Rueda (Velocidad Lineal + Velocidad Angular theta_dot)
 *                 + ESP32 DevKit V1 + envío por ESP-NOW
 * -------------------------------------------------------------------------
 * STANDALONE SKETCH: Flash ONLY to Remote ESP32 DevKit V1 #2 (Velocity / Theta-dot Node).
 * NOT compiled or flashed into main/main.ino (LilyGO T-SIM7672G).
 *
 * MAC DE ESTE TRANSMISOR (pre-vinculada en main/sensors/espnow_receiver.h):
 *   B8:BB:11:58:B6:48  ({0xB8, 0xBB, 0x11, 0x58, 0xB6, 0x48})
 *
 * RECEPTOR LILYGO T-SIM7672G:
 *   STA MAC confirmada: 28:84:85:38:CB:C4 | Canal Wi-Fi: 1
 *   (Nota: MAC anterior de prueba en banco: B8:BB:11:58:60:B8)
 *
 * CONEXIONES:
 *   Sensor Hall VCC -> 3V3 | GND -> GND | DO (Señal) -> GPIO 27
 *
 * CÁLCULO:
 *   Diámetro de rueda D = 0.80 m
 *   Vel_lineal [km/h] = ((PI * D) / dt_ms) * 3600
 *   En la LilyGO receptora (espnow_receiver.h):
 *     theta_dot [rad/s] = (Vel_lineal / 3.6) / (D / 2)
 *     theta [deg]       = integral(theta_dot * 180/PI * dt) mod 360
 *
 * Placa: "DOIT ESP32 DEVKIT V1" (core esp32 2.x o 3.x)
 */

#include <esp_now.h>
#include <esp_wifi.h>
#include <WiFi.h>
#include <esp_idf_version.h>

// Pin del sensor Hall magnético
const int sensorPin = 27;

// Diámetro de rueda y velocidad lineal
const float diameter = 0.80f;  // Diameter in meters (matches ESPNOW_DEFAULT_WHEEL_DIAM_M)
float Vel_lineal = 0.0f;

// Tiempo
unsigned long currentTime = 0;
unsigned long previousTime = 0;
unsigned long timeDifference = 0;
unsigned long Tiempo = 0;

// Estados
int previousState = LOW;
int currentState  = LOW;

unsigned long ultimoEnviado = 0;
int conteo = 0;

// Canal Wi-Fi (debe coincidir con la LilyGO en modo AP_STA Ch 1)
const int CANAL_WIFI = 1;

// MAC STA de la LilyGO T-SIM7672G receptora (anterior prueba en banco: 0xB8,0xBB,0x11,0x58,0x60,0xB8)
uint8_t broadcastAddress[] = {0x28, 0x84, 0x85, 0x38, 0xCB, 0xC4};

esp_now_peer_info_t peerInfo;

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 5, 0)
void OnDataSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status) {
#else
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
#endif
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(sensorPin, INPUT);

  Serial.println("NODE 2 - Wheel Speed / Theta-dot measurement ready");

  // Transmisor ESP-NOW en Canal 1
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  esp_wifi_set_channel(CANAL_WIFI, WIFI_SECOND_CHAN_NONE);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  // Registrar peer (LilyGO T-SIM7672G)
  memset(&peerInfo, 0, sizeof(peerInfo));
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = CANAL_WIFI;
  peerInfo.ifidx   = WIFI_IF_STA;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

  Serial.printf("TX MAC: %s -> RX %02X:%02X:%02X:%02X:%02X:%02X (Ch %d)\n",
                WiFi.macAddress().c_str(),
                broadcastAddress[0], broadcastAddress[1], broadcastAddress[2],
                broadcastAddress[3], broadcastAddress[4], broadcastAddress[5], CANAL_WIFI);
}

void loop() {
  // Leer sensor Hall
  currentState = digitalRead(sensorPin);

  // Transición de no detectar imán a detectar imán
  if ((previousState == LOW) && (currentState == HIGH)) {
    currentTime = millis();
    timeDifference = currentTime - previousTime;
    previousTime = currentTime;

    if (timeDifference > 0) {
      Vel_lineal = ((PI * diameter) / (float)timeDifference) * 3600.0f;
    }

    conteo = conteo + 1;
    delay(113);
  }

  if ((previousState == HIGH) && (currentState == LOW)) {
    delay(113);
  }

  Tiempo = millis();

  if ((Tiempo - ultimoEnviado) >= 1000) {
    ultimoEnviado = Tiempo;

    float omegaRads = (Vel_lineal / 3.6f) / (diameter * 0.5f);
    Serial.printf("Linear speed: %.2f km/h | theta_dot: %.3f rad/s\n", Vel_lineal, omegaRads);

    // Enviar float de 4 bytes por ESP-NOW (LilyGO deriva theta_dot y theta)
    esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *)&Vel_lineal, sizeof(Vel_lineal));
    if (result == ESP_OK) {
      Serial.println("Sent with success");
    } else {
      Serial.println("Error sending the data");
    }
  }

  previousState = currentState;
}
