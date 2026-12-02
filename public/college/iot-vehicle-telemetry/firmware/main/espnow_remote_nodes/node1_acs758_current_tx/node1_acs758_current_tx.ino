/*
 * NODE 1 EMISOR - Módulo ACS758 (salida OU1) + ESP32 DevKit V1 + envío por ESP-NOW
 * -------------------------------------------------------------------------
 * STANDALONE SKETCH: Flash ONLY to Remote ESP32 DevKit V1 #1 (Current Node).
 * NOT compiled or flashed into main/main.ino (LilyGO T-SIM7672G).
 *
 * CONEXIONES:
 *   Módulo VCC -> 3V3 | Módulo GND -> GND | Módulo OU1 -> GPIO34 | OU2 sin conectar
 *   IP+ e IP- en SERIE con la carga (tracción 48V).
 *
 * RECEPTOR LILYGO T-SIM7672G:
 *   STA MAC confirmada: 28:84:85:38:CB:C4 | Canal Wi-Fi: 1
 *   En main/sensors/espnow_receiver.h todo float de 4 bytes que no provenga
 *   de Node 2 (B8:BB:11:58:B6:48) se enruta automáticamente a Node 1 (Corriente A).
 *
 * Placa: "DOIT ESP32 DEVKIT V1" (core esp32 2.x o 3.x)
 */

#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_idf_version.h>

// ===================== CONFIGURACIÓN =====================

// MAC STA de la LilyGO T-SIM7672G receptora
uint8_t MAC_RECEPTOR[6] = {0x28, 0x84, 0x85, 0x38, 0xCB, 0xC4};

const int CANAL_WIFI = 1;                  // Debe ser igual en emisor y receptor (AP_STA Ch 1)
const int PIN_SENSOR = 34;                 // OU1 -> GPIO34 (ADC1, compatible con WiFi)

// Sensibilidad en mV/A a Vcc = 5 V según el chip:
//   050B: 40.0 | 100B: 20.0 | 150B: 13.3 | 200B: 10.0
//   050U: 60.0 | 100U: 40.0 | 150U: 26.7 | 200U: 20.0
const float SENSIBILIDAD_5V_mV_A = 40.0;   // <-- CAMBIA según tu chip

const float VCC_SENSOR = 3.3;
const bool  DIVISOR_ACTIVO = false;
const float R1 = 10000.0;
const float R2 = 20000.0;

const bool  MODO_AC = false;               // false = DC (promedio), true = AC (RMS)
const float FACTOR_GANANCIA = 1.000;       // = corriente_real / corriente_medida

const int   MUESTRAS_DC          = 512;
const unsigned long VENTANA_AC_MS    = 200;
const unsigned long PERIODO_ENVIO_MS = 250;

const unsigned long ESPERA_CALIBRACION_MS = 3000;
const int   MUESTRAS_CALIBRACION = 4000;
const float ZONA_MUERTA_A = 0.30;

// Auto-cero: corrige la deriva del cero (temperatura) mientras no hay carga
const bool  AUTOCERO_ACTIVO   = true;
const float UMBRAL_AUTOCERO_A = 2.0;       // DC: solo corrige si |I| < este valor
const float ALFA_AUTOCERO     = 0.05;      // Velocidad de corrección (0.01 lenta - 0.1 rápida)

// =========================================================

float factorDivisor;
float sensibilidad_mV_A;
float offset_mV = 0;
uint32_t enviosFallidos = 0;

volatile uint32_t entregados = 0;
volatile uint32_t perdidos   = 0;
volatile bool     ultimoEntregado = false;

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 5, 0)
void alEnviar(const wifi_tx_info_t *info, esp_now_send_status_t estado) {
#else
void alEnviar(const uint8_t *mac, esp_now_send_status_t estado) {
#endif
  if (estado == ESP_NOW_SEND_SUCCESS) {
    entregados++;
    ultimoEntregado = true;
  } else {
    perdidos++;
    ultimoEntregado = false;
  }
}

float leerVoltajeSensor_mV() {
  return analogReadMilliVolts(PIN_SENSOR) * factorDivisor;
}

float leerPromedio_mV(int n) {
  uint32_t suma = 0;
  for (int i = 0; i < n; i++) {
    suma += analogReadMilliVolts(PIN_SENSOR);
  }
  return (suma / (float)n) * factorDivisor;
}

void calibrarOffset() {
  Serial.println("# Calibrando cero... asegurate de que NO circule corriente.");
  delay(ESPERA_CALIBRACION_MS);
  leerPromedio_mV(200);
  offset_mV = leerPromedio_mV(MUESTRAS_CALIBRACION);
  Serial.printf("# Offset medido: %.1f mV (teorico bidireccional: %.1f mV)\n",
                offset_mV, VCC_SENSOR * 1000.0 / 2.0);
}


float medirCorrienteDC(float &vSensor_mV) {
  vSensor_mV = leerPromedio_mV(MUESTRAS_DC);
  return (vSensor_mV - offset_mV) / sensibilidad_mV_A;
}

float medirCorrienteAC(float &vSensor_mV) {
  double sumaCuadrados = 0, suma = 0;
  uint32_t n = 0;
  unsigned long t0 = millis();
  while (millis() - t0 < VENTANA_AC_MS) {
    float v = leerVoltajeSensor_mV() - offset_mV;
    suma += v;
    sumaCuadrados += (double)v * v;
    n++;
  }
  double media = suma / n;
  double varianza = sumaCuadrados / n - media * media;
  if (varianza < 0) varianza = 0;
  vSensor_mV = offset_mV + media;
  return sqrt(varianza) / sensibilidad_mV_A;
}

bool iniciarEspNow() {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  esp_wifi_set_channel(CANAL_WIFI, WIFI_SECOND_CHAN_NONE);
  if (esp_now_init() != ESP_OK) {
    Serial.println("# ERROR: no se pudo iniciar ESP-NOW");
    return false;
  }
  esp_now_register_send_cb(alEnviar);
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, MAC_RECEPTOR, 6);
  peer.channel = CANAL_WIFI;
  peer.ifidx   = WIFI_IF_STA;
  peer.encrypt = false;
  if (esp_now_add_peer(&peer) != ESP_OK) {
    Serial.println("# ERROR: no se pudo agregar el receptor");
    return false;
  }
  Serial.printf("# ESP-NOW listo. TX MAC: %s -> RX %02X:%02X:%02X:%02X:%02X:%02X (canal %d)\n",
                WiFi.macAddress().c_str(),
                MAC_RECEPTOR[0], MAC_RECEPTOR[1], MAC_RECEPTOR[2],
                MAC_RECEPTOR[3], MAC_RECEPTOR[4], MAC_RECEPTOR[5], CANAL_WIFI);
  return true;
}

void setup() {
  Serial.begin(115200);
  delay(500);
  analogReadResolution(12);
  analogSetPinAttenuation(PIN_SENSOR, ADC_11db);
  factorDivisor     = DIVISOR_ACTIVO ? (R1 + R2) / R2 : 1.0;
  sensibilidad_mV_A = SENSIBILIDAD_5V_mV_A * (VCC_SENSOR / 5.0);
  Serial.println("# NODE 1 EMISOR - ACS758 (OU1) + ESP32 DevKit V1");
  Serial.printf("# Vcc: %.1f V | Sensibilidad: %.2f mV/A | Modo: %s\n",
                VCC_SENSOR, sensibilidad_mV_A, MODO_AC ? "AC (RMS)" : "DC");
  iniciarEspNow();
  calibrarOffset();
  Serial.println("# Enviando corriente_A por ESP-NOW...");
}

void loop() {
  if (Serial.available() && Serial.read() == 'c') calibrarOffset();
  static unsigned long ultimoEnvio = 0;
  if (millis() - ultimoEnvio < PERIODO_ENVIO_MS) return;
  ultimoEnvio = millis();

  float vSensor_mV;
  float corriente = MODO_AC ? medirCorrienteAC(vSensor_mV) : medirCorrienteDC(vSensor_mV);
  if (AUTOCERO_ACTIVO) {
    if (MODO_AC || fabs(corriente) < UMBRAL_AUTOCERO_A) {
      offset_mV += ALFA_AUTOCERO * (vSensor_mV - offset_mV);
    }
  }
  corriente *= FACTOR_GANANCIA;
  if (fabs(corriente) < ZONA_MUERTA_A) corriente = 0.0;

  esp_err_t r = esp_now_send(MAC_RECEPTOR, (uint8_t *)&corriente, sizeof(corriente));
  if (r != ESP_OK) enviosFallidos++;

  Serial.printf("%.3f A | offset: %.1f mV | %s | entregados: %lu | perdidos: %lu\n",
                corriente, offset_mV,
                r != ESP_OK ? "ERROR AL ENVIAR" : (ultimoEntregado ? "RECIBIDO" : "SIN CONFIRMAR"),
                (unsigned long)entregados, (unsigned long)perdidos);
}
