/**
 * power_18650.h
 * 18650 Li-Ion Battery & Solar Input Voltage Monitor
 * Outputs raw Millivolts (mV) and Volts (V) with glitch-rejecting multisampling (No %)
 */
#ifndef POWER_18650_H
#define POWER_18650_H

#include "../config.h"
#include <esp32-hal-adc.h>

class Power18650 {
public:
    void begin() {
        pinMode(BOARD_BAT_ADC_PIN, INPUT);
        pinMode(BOARD_SOLAR_ADC_PIN, INPUT);
        analogReadResolution(12);
        analogSetAttenuation(ADC_11db);
        analogSetPinAttenuation(BOARD_BAT_ADC_PIN, ADC_11db);
        analogSetPinAttenuation(BOARD_SOLAR_ADC_PIN, ADC_11db);

        _initialized = false;
        _zeroStreak = 0;
        for (int i = 0; i < 8; i++) {
            sample();
            delay(2);
        }
    }

    void update(KartTelemetry &t) {
        sample();
        t.vbatMv  = _filteredBatMv;
        t.vbatV   = (float)_filteredBatMv / 1000.0f;
        t.solarMv = _filteredSolarMv;
        t.solarV  = (float)_filteredSolarMv / 1000.0f;
    }

private:
    uint16_t _filteredBatMv   = 0;
    uint16_t _filteredSolarMv = 0;
    uint8_t  _zeroStreak      = 0;
    bool     _initialized     = false;

    static uint32_t readBurstMaxMv(uint8_t pin) {
        // Take 4 rapid micro-samples and pick the clean upper-median sample
        // to reject occasional 0 mV SAR ADC arbitration glitches during Wi-Fi TX bursts
        uint32_t s[4];
        for (int i = 0; i < 4; i++) {
            s[i] = (uint32_t)analogReadMilliVolts(pin) * 2U;
        }
        // Simple sort of 4 elements
        for (int i = 0; i < 3; i++) {
            for (int j = i + 1; j < 4; j++) {
                if (s[j] < s[i]) {
                    uint32_t tmp = s[i]; s[i] = s[j]; s[j] = tmp;
                }
            }
        }
        // Average the two middle/upper valid samples (s[2] and s[3])
        return (s[2] + s[3]) / 2U;
    }

    void sample() {
        uint32_t rawBatMv = readBurstMaxMv(BOARD_BAT_ADC_PIN);
        uint32_t rawSolMv = readBurstMaxMv(BOARD_SOLAR_ADC_PIN);

        if (rawBatMv >= 2000) {
            _zeroStreak = 0;
            if (!_initialized || _filteredBatMv < 2000) {
                _filteredBatMv = (uint16_t)rawBatMv;
                _initialized = true;
            } else {
                _filteredBatMv = (uint16_t)(((uint32_t)_filteredBatMv * 7U + rawBatMv) / 8U);
            }
        } else {
            // Require 8 consecutive low cycles (~260ms) before reporting battery switch OFF (0V),
            // so transient Wi-Fi SAR glitches never overwrite a real 3.90V reading with 0!
            if (_zeroStreak < 20) _zeroStreak++;
            if (!_initialized || _zeroStreak >= 8) {
                _filteredBatMv = (uint16_t)(rawBatMv < 80 ? 0 : rawBatMv);
                _initialized = true;
            }
        }

        _filteredSolarMv = (uint16_t)(((uint32_t)_filteredSolarMv * 5U + rawSolMv) / 6U);
    }
};

#endif
