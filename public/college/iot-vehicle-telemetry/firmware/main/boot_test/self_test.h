/**
 * self_test.h
 * Parametric Hardware & Connectivity Self-Test Registry (BIST)
 *
 * Designed so new future sensors can be added in 1 line using:
 *   selfTest.registerSensor("sensor_key", testCallbackFunction);
 *
 * Automatically tests and generates JSON status for:
 *  1) Wi-Fi Station & Local WebSocket Server
 *  2) 4G LTE Movistar SIM7672G & Multi-GNSS Engine
 *  3) Bosch BMI160 6-DOF Gyroscope & Accelerometer + Die Temp
 *  4) 18650 Battery Module ADC (Volts & mV, no %)
 *  5) DS3231 TCXO Battery Clock + AT24C32 EEPROM
 *  6) 32GB MicroSD Card SPI Logger
 */
#ifndef SELF_TEST_H
#define SELF_TEST_H

#include "../config.h"
#include <WiFi.h>
#include <Wire.h>

#define MAX_PARAMETRIC_TESTS 16

typedef bool (*SensorTestFn)(const KartTelemetry &t, String &stateOut, String &shortOut, String &detailOut);

struct ParametricTestEntry {
    const char *key;
    const char *label;
    SensorTestFn fn;
};

class SelfTestEngine {
public:
    SelfTestEngine() : _count(0) {
        // Register all 10 SOTA kart & instrumentation subsystems
        registerSensor("wifi",          "Wi-Fi AP+STA",     testWifi);
        registerSensor("4g_lte",        "4G SIM767x",       test4gLte);
        registerSensor("gnss_gps",      "Multi-GNSS",       testGnssGps);
        registerSensor("ina_48v_dc",    "INA228 48V Bus",   testIna48vDc);
        registerSensor("sht31_env",     "Red SHT31-DIS",    testSht31Env);
        registerSensor("ds18b20_probe", "DS18B20 1-Wire",   testDs18b20);
        registerSensor("gyro_bmi160",   "BMI160 6-DOF",     testGyroBmi160);
        registerSensor("battery_18650", "18650 Li-Ion",     testBattery18650);
        registerSensor("rtc_ds3231",    "DS3231 TCXO RTC",  testRtcDs3231);
        registerSensor("sd_32gb",       "32GB MicroSD",     testSd32Gb);
    }

    // Add any future sensor test function here (e.g. hall_rpm, brake_pressure, motor_temp)
    bool registerSensor(const char *sensorKey, const char *label, SensorTestFn fn) {
        if (_count >= MAX_PARAMETRIC_TESTS) return false;
        _tests[_count].key   = sensorKey;
        _tests[_count].label = label;
        _tests[_count].fn    = fn;
        _count++;
        return true;
    }

    // Runs all registered tests and populates a JSON object string for Supabase `test` column & live WebSocket
    String runAllToJson(const KartTelemetry &t) {
        String json = "{";
        int passed = 0;

        for (int i = 0; i < _count; i++) {
            String st = "CHK", sh = "--", detail = "";
            bool ok = _tests[i].fn(t, st, sh, detail);
            if (ok) passed++;

            json += "\"";
            json += _tests[i].key;
            json += "\":{\"ok\":";
            json += (ok ? "true" : "false");
            json += ",\"state\":\"";
            json += st;
            json += "\",\"short\":\"";
            json += sh;
            json += "\",\"info\":\"";
            json += detail;
            json += "\"},";
        }

        json += "\"summary\":{\"passed\":" + String(passed) + ",\"total\":" + String(_count) + "}}";
        _lastReportJson = json;
        return json;
    }

    // Prints a clean, non-truncating formatted boot self-test report to USB Serial
    void printBootTable(const KartTelemetry &t) {
        USB_OUT.println(F("\n+--------------------+--------+----------------------------------------------+"));
        USB_OUT.println(F("| SUBSYSTEM          | STATUS | LIVE MEASUREMENT & DIAGNOSTIC                |"));
        USB_OUT.println(F("+--------------------+--------+----------------------------------------------+"));
        int passed = 0;
        for (int i = 0; i < _count; i++) {
            String st = "CHK", sh = "--", detail = "";
            bool ok = _tests[i].fn(t, st, sh, detail);
            if (ok) passed++;
            char row[110];
            snprintf(row, sizeof(row), "| %-18s | %-6s | %-44.44s |",
                     _tests[i].label, st.c_str(), detail.c_str());
            USB_OUT.println(row);
            delay(2); // Prevent USB CDC FIFO overflow
        }
        USB_OUT.println(F("+--------------------+--------+----------------------------------------------+"));
        USB_OUT.printf("  BOOT BIST RESULT: %d / %d Subsystems Active (Cloud Sync: %s)\n\n",
                       passed, _count, ENABLE_SUPABASE_SYNC ? "ENABLED" : "LOCAL-ONLY 30Hz MODE");
    }

    const String& getLastReportJson() const { return _lastReportJson; }

    // --- Built-in Parametric Test Callbacks ---

    static bool testWifi(const KartTelemetry &t, String &stateOut, String &shortOut, String &detailOut) {
        if (WiFi.status() == WL_CONNECTED) {
            stateOut  = "PASS";
            shortOut  = WiFi.localIP().toString();
            detailOut = String(t.wifiSsid) + " " + WiFi.localIP().toString() + " (" + String(WiFi.RSSI()) + "dBm)";
            return true;
        }
        stateOut  = "AP";
        shortOut  = "192.168.4.1";
        detailOut = "Hotspot AP Mode (192.168.4.1)";
        return true;
    }

    static bool test4gLte(const KartTelemetry &t, String &stateOut, String &shortOut, String &detailOut) {
        if (!t.modemAwake) {
            stateOut  = "CHK";
            shortOut  = "NO UART";
            detailOut = "Modem OFF (Check 18650 switch / IO18)";
            return false;
        }
        bool reg = (t.lteRegStatus == 1 || t.lteRegStatus == 5);
        bool hasSig = (t.lteCsq >= 0 && t.lteCsq < 32);
        stateOut  = reg ? "PASS" : "WAIT";
        shortOut  = hasSig ? ("CSQ:" + String(t.lteCsq)) : "NO SIM/ANT";
        detailOut = String("SIM767x OK | CSQ:") + String(t.lteCsq) + " CEREG:" + String(t.lteRegStatus);
        return true;
    }

    static bool testGnssGps(const KartTelemetry &t, String &stateOut, String &shortOut, String &detailOut) {
        if (!t.modemAwake || !t.gnssPowered) {
            stateOut  = "CHK";
            shortOut  = "GNSS OFF";
            detailOut = "GNSS LNA OFF";
            return false;
        }
        if (t.gpsFix >= 2) {
            const char *place = (t.placeConfirmed == 1) ? "UTP" : (t.placeConfirmed == 2 ? "PEREIRA" : "LOCK");
            stateOut  = "PASS";
            shortOut  = String(t.gpsFix) + "D " + String(t.satellites) + "SV";
            detailOut = String(t.gpsFix) + "D Fix " + String(t.satellites) + "SV HDOP:" + String(t.hdop, 1) + " " + place;
            return true;
        }
        stateOut  = "SCAN";
        shortOut  = String(t.satsInView) + "SV " + String(t.maxCn0DbHz) + "dB";
        detailOut = String("Sky Scan: ") + String(t.satsInView) + "SV in view, Peak SNR:" + String(t.maxCn0DbHz) + "dBHz";
        return true;
    }

    static bool testIna48vDc(const KartTelemetry &t, String &stateOut, String &shortOut, String &detailOut) {
        if (!t.inaReady) {
            stateOut  = "CHK";
            shortOut  = "NO ACK";
            detailOut = "NO_I2C_ACK (SDA=IO6, SCL=IO7)";
            return false;
        }
        const char *chip = (t.inaChipType == 2) ? "INA228" : "INA226";
        stateOut = "PASS";
        char sbuf[24];
        snprintf(sbuf, sizeof(sbuf), "%.2fV %.1fA", t.inaBusV, t.inaCurrentA);
        shortOut = String(sbuf);

        char buf[90];
        snprintf(buf, sizeof(buf), "%s 0x%02X | %.2fV %.2fA %.1fW",
                 chip, t.inaAddr, t.inaBusV, t.inaCurrentA, t.inaPowerW);
        detailOut = String(buf);
        return true;
    }

    static bool testSht31Env(const KartTelemetry &t, String &stateOut, String &shortOut, String &detailOut) {
        if (!t.shtReady || t.shtCrcOk == 0) {
            stateOut  = "CHK";
            shortOut  = "NO ACK";
            detailOut = "NO_I2C_ACK (SDA=IO40, SCL=IO39)";
            return false;
        }
        stateOut = "PASS";
        char sbuf[24];
        snprintf(sbuf, sizeof(sbuf), "%.1fC %.0f%%", t.shtTempC, t.shtHumRh);
        shortOut = String(sbuf);

        char buf[80];
        snprintf(buf, sizeof(buf), "0x%02X %.2fC %.1f%%RH Dew:%.1fC CRC:%lu",
                 t.shtAddr, t.shtTempC, t.shtHumRh, t.dewPointC, (unsigned long)t.shtCrcOk);
        detailOut = String(buf);
        return true;
    }

    static bool testDs18b20(const KartTelemetry &t, String &stateOut, String &shortOut, String &detailOut) {
        if (!t.ds18Ready || t.ds18Count == 0) {
            stateOut = "CHK";
            if (t.ds18LineState == 2) {
                shortOut  = "IO" + String(t.ds18Pin) + " LOW!";
                detailOut = "IO" + String(t.ds18Pin) + " STUCK LOW (0V) - Check DATA/GND short!";
            } else {
                shortOut  = "IO" + String(t.ds18Pin) + " OPEN";
                detailOut = "IO" + String(t.ds18Pin) + "=3.3V HIGH, No Pulse (Check DATA + 4.7k)";
            }
            return false;
        }
        stateOut = "PASS";
        char sbuf[24];
        snprintf(sbuf, sizeof(sbuf), "%.1fC IO%u", t.ds18CtrlC, t.ds18Pin);
        shortOut = String(sbuf);

        char buf[84];
        if (t.ds18MotorPresent) {
            snprintf(buf, sizeof(buf), "IO%u (%u probes) Ctrl:%.2fC Mot:%.2fC",
                     t.ds18Pin, t.ds18Count, t.ds18CtrlC, t.ds18MotorC);
        } else {
            snprintf(buf, sizeof(buf), "IO%u Ctrl:%.2fC CRC:%lu",
                     t.ds18Pin, t.ds18CtrlC, (unsigned long)t.ds18CrcOk);
        }
        detailOut = String(buf);
        return true;
    }

    static bool testGyroBmi160(const KartTelemetry &t, String &stateOut, String &shortOut, String &detailOut) {
        bool ok = t.imuReady;
        if (!ok) {
            Wire.beginTransmission(0x68);
            bool ack68 = (Wire.endTransmission() == 0);
            Wire.beginTransmission(0x69);
            bool ack69 = (Wire.endTransmission() == 0);
            ok = (ack68 || ack69);
        }
        if (ok) {
            stateOut = "PASS";
            char sbuf[24];
            snprintf(sbuf, sizeof(sbuf), "0x%02X %.1fC", t.imuAddr, t.gyroTempC);
            shortOut = String(sbuf);
            char dbuf[72];
            snprintf(dbuf, sizeof(dbuf), "0x%02X %.1fC | R:%.1f P:%.1f Y:%.1f",
                     t.imuAddr, t.gyroTempC, t.roll, t.pitch, t.yaw);
            detailOut = String(dbuf);
            return true;
        }
        stateOut  = "CHK";
        shortOut  = "NO ACK";
        detailOut = "NO_I2C_ACK (SDA=IO1, SCL=IO2)";
        return false;
    }

    static bool testBattery18650(const KartTelemetry &t, String &stateOut, String &shortOut, String &detailOut) {
        if (t.vbatMv >= 2500) {
            stateOut  = "PASS";
            shortOut  = String(t.vbatV, 2) + "V";
            detailOut = String(t.vbatMv) + " mV (" + String(t.vbatV, 3) + " V) Li-Ion OK";
            return true;
        }
        if (t.vbatMv < 300) {
            stateOut  = "USB";
            shortOut  = "SW OFF";
            detailOut = "0mV (USB Powered - Flip 18650 Switch ON)";
            return false;
        }
        stateOut  = "LOW";
        shortOut  = String(t.vbatV, 2) + "V";
        detailOut = String(t.vbatMv) + " mV (Low / Check Cell)";
        return false;
    }

    static bool testRtcDs3231(const KartTelemetry &t, String &stateOut, String &shortOut, String &detailOut) {
        if (t.rtcReady) {
            stateOut  = "PASS";
            shortOut  = String(t.rtcTempC, 1) + "C OK";
            detailOut = String(t.isoTimestamp) + " (" + String(t.rtcTempC, 2) + "C)";
            return true;
        }
        stateOut  = t.ntpSynced ? "NTP" : "CHK";
        shortOut  = t.ntpSynced ? "NTP UTC" : "NO ACK";
        detailOut = String("NO_ACK_IO42_41 (") + (t.ntpSynced ? "NTP:" : "UPTIME:") + String(t.isoTimestamp) + ")";
        return false;
    }

    static bool testSd32Gb(const KartTelemetry &t, String &stateOut, String &shortOut, String &detailOut) {
        if (t.sdMounted) {
            stateOut  = "PASS";
            shortOut  = String(t.sdLogKb) + " KB";
            detailOut = "Boot #" + String(t.bootCount) + " | " + String(t.sdLogKb) + " KB Logged";
            return true;
        }
        stateOut  = "CHK";
        shortOut  = "NO CARD";
        detailOut = "NO_CARD (SPI CS=13, MOSI=14, SCK=21, MISO=47)";
        return false;
    }

private:
    ParametricTestEntry _tests[MAX_PARAMETRIC_TESTS];
    int _count;
    String _lastReportJson = "{}";
};

#endif
