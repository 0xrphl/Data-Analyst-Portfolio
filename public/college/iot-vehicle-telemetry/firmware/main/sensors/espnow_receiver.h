/**
 * espnow_receiver.h
 * LilyGO T-SIM7672G (ESP32-S3) Dual-Node ESP-NOW Telemetry Receiver
 * Node 1: Remote Current Sensor ESP32 (A)
 * Node 2: Wheel Linear Velocity (km/h) + Angular Velocity theta_dot (rad/s) + Angle theta (deg)
 */
#ifndef ESPNOW_RECEIVER_H
#define ESPNOW_RECEIVER_H

#include "../config.h"
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <Preferences.h>
#include <math.h>

struct __attribute__((packed)) EspNowKartPacket {
    uint8_t  nodeId;     // 1 = Current Node, 2 = Velocity / Theta-dot Node
    uint8_t  flags;      // bit0=current, bit1=vel_kmh, bit2=omega_rads, bit3=theta_deg
    uint16_t seq;
    float    currentA;
    float    velKmh;
    float    omegaRads;
    float    thetaDeg;
};

struct EspNowCalibration {
    float   wheelDiameterM = ESPNOW_DEFAULT_WHEEL_DIAM_M;
    float   currScale      = 1.0000f;
    float   currOffsetA    = 0.0000f;
    float   velScale       = 1.0000f;
    bool    hasCurrMac     = false;
    uint8_t currMac[6]     = {0};
    // Pre-bound Wheel Velocity (km/h) ESP32 transmitter MAC (verified live): B8:BB:11:58:B6:48
    bool    hasVelMac      = true;
    uint8_t velMac[6]      = {0xB8, 0xBB, 0x11, 0x58, 0xB6, 0x48};
};

class EspNowReceiver {
public:
    bool begin(KartTelemetry &t) {
        _instance = this;
        loadCalibration();
        if (WiFi.getMode() == WIFI_MODE_NULL) WiFi.mode(WIFI_STA);

        String macStr = WiFi.macAddress();
        strncpy(t.espnowRxMac, macStr.c_str(), sizeof(t.espnowRxMac) - 1);
        t.espnowRxMac[sizeof(t.espnowRxMac) - 1] = '\0';

        uint8_t ch = 1; wifi_second_chan_t sc = WIFI_SECOND_CHAN_NONE;
        if (esp_wifi_get_channel(&ch, &sc) == ESP_OK) t.espnowChannel = ch;

        esp_now_deinit();
        if (esp_now_init() != ESP_OK) {
            USB_OUT.println(F("[ESP-NOW] Init FAILED"));
            _ready = false; t.espnowReady = false;
            return false;
        }
        esp_now_register_recv_cb(onDataRecvStatic);
        _ready = true; t.espnowReady = true;
        if (_cal.hasCurrMac) formatMac(_cal.currMac, t.espnowCurrMac, sizeof(t.espnowCurrMac));
        if (_cal.hasVelMac)  formatMac(_cal.velMac,  t.espnowVelMac,  sizeof(t.espnowVelMac));
        USB_OUT.printf("[ESP-NOW] RX Ready | LilyGO MAC: %s | Ch: %u (Node1:Curr + Node2:Vel/Theta)\n",
                       t.espnowRxMac, t.espnowChannel);
        return true;
    }

    void update(KartTelemetry &t) {
        if (!_ready) { t.espnowReady = false; return; }
        t.espnowReady = true;
        uint8_t ch = 1; wifi_second_chan_t sc = WIFI_SECOND_CHAN_NONE;
        if (esp_wifi_get_channel(&ch, &sc) == ESP_OK) t.espnowChannel = ch;

        unsigned long now = millis();
        portENTER_CRITICAL(&_mux);
        float rawCurr = _rxCurrRawA; uint32_t cPkts = _rxCurrPkts; unsigned long cMs = _lastCurrMs;
        uint8_t cMac[6]; memcpy(cMac, _lastCurrMac, 6);
        float rawVel = _rxVelKmh, rawOmega = _rxOmegaRads, rawTheta = _rxThetaDeg;
        uint32_t vPkts = _rxVelPkts; unsigned long vMs = _lastVelMs;
        uint8_t vMac[6]; memcpy(vMac, _lastVelMac, 6);
        portEXIT_CRITICAL(&_mux);

        t.espnowCurrRawA   = rawCurr;
        t.espnowCurrA      = (rawCurr * _cal.currScale) + _cal.currOffsetA;
        t.espnowCurrPkts   = cPkts;
        t.espnowCurrOnline = (cPkts > 0) && ((now - cMs) < ESPNOW_NODE_TIMEOUT_MS);
        if (cPkts > 0) formatMac(cMac, t.espnowCurrMac, sizeof(t.espnowCurrMac));

        t.espnowVelKmh     = rawVel * _cal.velScale;
        t.espnowOmegaRads  = rawOmega * _cal.velScale;
        t.espnowThetaDeg   = rawTheta;
        t.espnowVelPkts    = vPkts;
        t.espnowVelOnline  = (vPkts > 0) && ((now - vMs) < ESPNOW_NODE_TIMEOUT_MS);
        if (vPkts > 0) formatMac(vMac, t.espnowVelMac, sizeof(t.espnowVelMac));
        t.espnowTotalPkts  = cPkts + vPkts;

        if (cPkts > _lastLoggedCurrPkts && (cPkts == 1 || (cPkts % 20) == 0)) {
            _lastLoggedCurrPkts = cPkts;
            USB_OUT.printf("[ESP-NOW RX] Node1(Curr) MAC=%s | I=%.3f A (pkts=%lu)\n",
                           t.espnowCurrMac, t.espnowCurrA, (unsigned long)cPkts);
        }
        if (vPkts > _lastLoggedVelPkts && (vPkts == 1 || (vPkts % 20) == 0)) {
            _lastLoggedVelPkts = vPkts;
            USB_OUT.printf("[ESP-NOW RX] Node2(Vel) MAC=%s | V=%.2f km/h w=%.2f rad/s (pkts=%lu)\n",
                           t.espnowVelMac, t.espnowVelKmh, t.espnowOmegaRads, (unsigned long)vPkts);
        }
    }

    const EspNowCalibration& getCalibration() const { return _cal; }
    void setWheelDiameter(float d) { if (d >= 0.05f && d <= 3.0f) { _cal.wheelDiameterM = d; saveCalibration(); } }
    void setCurrentCalibration(float s, float o) { if (s >= 0.01f && s <= 100.0f) _cal.currScale = s; _cal.currOffsetA = o; saveCalibration(); }
    void zeroCurrentOffset() { portENTER_CRITICAL(&_mux); float r = _rxCurrRawA; portEXIT_CRITICAL(&_mux); _cal.currOffsetA = -(_cal.currScale * r); saveCalibration(); }
    void resetCalibration() { _cal = EspNowCalibration{}; saveCalibration(); }

    bool bindNodeMac(uint8_t nodeId, const String &macStr) {
        uint8_t mac[6]; if (!parseMac(macStr, mac)) return false;
        if (nodeId == 1) { memcpy(_cal.currMac, mac, 6); _cal.hasCurrMac = true; }
        else if (nodeId == 2) { memcpy(_cal.velMac, mac, 6); _cal.hasVelMac = true; }
        else return false;
        saveCalibration(); return true;
    }

    String buildCalibrationJson(const KartTelemetry &t) const {
        char buf[460];
        snprintf(buf, sizeof(buf),
                 "{\"ready\":%s,\"rx_mac\":\"%s\",\"channel\":%u,\"wheel_diam_m\":%.4f,"
                 "\"curr_scale\":%.4f,\"curr_offset_a\":%.4f,\"vel_scale\":%.4f,"
                 "\"node1_curr\":{\"online\":%s,\"mac\":\"%s\",\"curr_a\":%.3f,\"pkts\":%lu},"
                 "\"node2_vel\":{\"online\":%s,\"mac\":\"%s\",\"vel_kmh\":%.2f,\"omega_rads\":%.3f,\"theta_deg\":%.2f,\"pkts\":%lu}}",
                 _ready ? "true" : "false", t.espnowRxMac, t.espnowChannel, _cal.wheelDiameterM,
                 _cal.currScale, _cal.currOffsetA, _cal.velScale,
                 t.espnowCurrOnline ? "true" : "false", t.espnowCurrMac, t.espnowCurrA, (unsigned long)t.espnowCurrPkts,
                 t.espnowVelOnline ? "true" : "false", t.espnowVelMac, t.espnowVelKmh, t.espnowOmegaRads, t.espnowThetaDeg, (unsigned long)t.espnowVelPkts);
        return String(buf);
    }

private:
    static EspNowReceiver *_instance;
    portMUX_TYPE _mux = portMUX_INITIALIZER_UNLOCKED;
    EspNowCalibration _cal;
    bool _ready = false;
    float _rxCurrRawA = 0, _rxVelKmh = 0, _rxOmegaRads = 0, _rxThetaDeg = 0;
    uint32_t _rxCurrPkts = 0, _rxVelPkts = 0;
    uint32_t _lastLoggedCurrPkts = 0, _lastLoggedVelPkts = 0;
    unsigned long _lastCurrMs = 0, _lastVelMs = 0;
    uint8_t _lastCurrMac[6] = {0}, _lastVelMac[6] = {0};

#if defined(ESP_IDF_VERSION) && (ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0))
    static void onDataRecvStatic(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
        if (!_instance || !info || !data || len <= 0) return;
        _instance->handlePacket(info->src_addr, data, len);
    }
#else
    static void onDataRecvStatic(const uint8_t *mac, const uint8_t *data, int len) {
        if (!_instance || !mac || !data || len <= 0) return;
        _instance->handlePacket(mac, data, len);
    }
#endif

    void handlePacket(const uint8_t *srcMac, const uint8_t *data, int len) {
        unsigned long now = millis();
        portENTER_CRITICAL_ISR(&_mux);
        float r = (_cal.wheelDiameterM > 0.05f) ? (_cal.wheelDiameterM * 0.5f) : 0.40f;

        if (len == (int)sizeof(EspNowKartPacket)) {
            EspNowKartPacket pkt;
            memcpy(&pkt, data, sizeof(pkt));
            if (pkt.nodeId == 1) {
                _rxCurrRawA = pkt.currentA; _rxCurrPkts++; _lastCurrMs = now;
                memcpy(_lastCurrMac, srcMac, 6);
            } else {
                _rxVelKmh = pkt.velKmh;
                _rxOmegaRads = (pkt.flags & 0x04) ? pkt.omegaRads : ((pkt.velKmh / 3.6f) / r);
                if (pkt.flags & 0x08) _rxThetaDeg = pkt.thetaDeg;
                else integrateTheta(now);
                _rxVelPkts++; _lastVelMs = now; memcpy(_lastVelMac, srcMac, 6);
            }
        } else if (len == (int)sizeof(float)) {
            float val = 0.0f; memcpy(&val, data, sizeof(float));
            // Route 4-byte float: if sender matches bound Node 2 (Velocity) -> Vel/Theta;
            // otherwise default to Node 1 (ACS758 Current sensor) so emisor_acs758_corriente.ino works out-of-the-box!
            bool isVel = _cal.hasVelMac && (memcmp(srcMac, _cal.velMac, 6) == 0);
            if (isVel) {
                _rxVelKmh = val; _rxOmegaRads = (val / 3.6f) / r; integrateTheta(now);
                _rxVelPkts++; _lastVelMs = now; memcpy(_lastVelMac, srcMac, 6);
            } else {
                _rxCurrRawA = val; _rxCurrPkts++; _lastCurrMs = now; memcpy(_lastCurrMac, srcMac, 6);
            }
        } else if (len == 2 * (int)sizeof(float) || len == 3 * (int)sizeof(float)) {
            float vals[3] = {0, 0, 0}; memcpy(vals, data, len);
            _rxVelKmh = vals[0]; _rxOmegaRads = vals[1];
            if (len == 3 * (int)sizeof(float)) _rxThetaDeg = vals[2]; else integrateTheta(now);
            _rxVelPkts++; _lastVelMs = now; memcpy(_lastVelMac, srcMac, 6);
        }
        portEXIT_CRITICAL_ISR(&_mux);
    }

    inline void integrateTheta(unsigned long now) {
        if (_lastVelMs > 0 && now > _lastVelMs) {
            float dt = (float)(now - _lastVelMs) / 1000.0f;
            if (dt < 5.0f) {
                _rxThetaDeg = fmodf(_rxThetaDeg + _rxOmegaRads * (180.0f / PI) * dt, 360.0f);
                if (_rxThetaDeg < 0.0f) _rxThetaDeg += 360.0f;
            }
        }
    }

    void loadCalibration() {
        Preferences p;
        if (p.begin("espnow_cal", true)) {
            _cal.wheelDiameterM = p.getFloat("wdiam", ESPNOW_DEFAULT_WHEEL_DIAM_M);
            _cal.currScale      = p.getFloat("cscl",  1.0000f);
            _cal.currOffsetA    = p.getFloat("coff",  0.0000f);
            _cal.velScale       = p.getFloat("vscl",  1.0000f);
            _cal.hasCurrMac     = p.getBool("hcmac",  false);
            _cal.hasVelMac      = p.getBool("hvmac",  true);
            if (_cal.hasCurrMac) p.getBytes("cmac", _cal.currMac, 6);
            if (p.isKey("vmac")) p.getBytes("vmac", _cal.velMac,  6);
            p.end();
        }
    }

    void saveCalibration() {
        Preferences p;
        if (p.begin("espnow_cal", false)) {
            p.putFloat("wdiam", _cal.wheelDiameterM); p.putFloat("cscl", _cal.currScale);
            p.putFloat("coff",  _cal.currOffsetA);    p.putFloat("vscl", _cal.velScale);
            p.putBool("hcmac",  _cal.hasCurrMac);     p.putBool("hvmac", _cal.hasVelMac);
            if (_cal.hasCurrMac) p.putBytes("cmac", _cal.currMac, 6);
            if (_cal.hasVelMac)  p.putBytes("vmac", _cal.velMac,  6);
            p.end();
        }
    }

    static void formatMac(const uint8_t *m, char *out, size_t sz) {
        snprintf(out, sz, "%02X:%02X:%02X:%02X:%02X:%02X", m[0], m[1], m[2], m[3], m[4], m[5]);
    }

    static bool parseMac(const String &s, uint8_t out[6]) {
        unsigned int b[6];
        if (sscanf(s.c_str(), "%x:%x:%x:%x:%x:%x", &b[0], &b[1], &b[2], &b[3], &b[4], &b[5]) != 6) return false;
        for (int i = 0; i < 6; i++) out[i] = (uint8_t)b[i];
        return true;
    }
};

EspNowReceiver *EspNowReceiver::_instance = nullptr;
#endif
