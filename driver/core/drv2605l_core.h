/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2026 Reptaide.
 *
 * Released under the terms of the MIT License.
 * See LICENSE in the root of this repository for the full license text.
 */

#ifndef DRV2605L_CORE_H
#define DRV2605L_CORE_H

#include <stdint.h>

#define DRV2605L_I2C_ADDRESS     0x5AU // Indirizzo I2C del dispositivo (fisso)
#define DRV2605L_DEVICE_ID       7U    // Valore di DEVICE_ID per il DRV2605L
#define DRV2605L_SEQUENCE_LENGTH 8U    // Numero di slot della sequenza

#ifdef __cplusplus
extern "C" {
#endif

    typedef struct drv2605l_t drv2605l_t;

    /**
     * @brief Definisce i possibili errori restituiti dalle funzioni.
     */
    typedef enum {
        DRV2605L_ERR_OK            = 0, // Successo
        DRV2605L_ERR_INVALID_ARG   = 1, // Parametri non validi
        DRV2605L_ERR_FAIL          = 2, // Errore di comunicazione o dispositivo non riconosciuto
        DRV2605L_ERR_TIMEOUT       = 3, // Operazione oltre il tempo massimo
        DRV2605L_ERR_INVALID_STATE = 4, // Dispositivo non configurato per l'operazione richiesta
    } drv2605l_err_t;

    /**
     * @brief Definisce le modalità di funzionamento.
     */
    typedef enum {
        DRV2605L_MODE_INTERNAL_TRIGGER       = 0, // Trigger interno
        DRV2605L_MODE_EXTERNAL_TRIGGER_EDGE  = 1, // Trigger esterno sul fronte del pin IN/TRIG
        DRV2605L_MODE_EXTERNAL_TRIGGER_LEVEL = 2, // Trigger esterno sul livello del pin IN/TRIG
        DRV2605L_MODE_PWM_ANALOG_INPUT       = 3, // Ingresso PWM o analogico sul pin IN/TRIG
        DRV2605L_MODE_AUDIO_TO_VIBE          = 4, // Audio-to-Vibe
        DRV2605L_MODE_REAL_TIME_PLAYBACK     = 5, // Real-Time Playback (RTP)
        DRV2605L_MODE_DIAGNOSTICS            = 6, // Diagnostica
        DRV2605L_MODE_AUTO_CALIBRATION       = 7, // Calibrazione automatica
    } drv2605l_mode_t;

    /**
     * @brief Definisce le librerie degli effetti.
     */
    typedef enum {
        DRV2605L_LIBRARY_EMPTY = 0, // Nessuna libreria
        DRV2605L_LIBRARY_A     = 1, // TS2200 Library A (ERM, solo open-loop)
        DRV2605L_LIBRARY_B     = 2, // TS2200 Library B (ERM)
        DRV2605L_LIBRARY_C     = 3, // TS2200 Library C (ERM)
        DRV2605L_LIBRARY_D     = 4, // TS2200 Library D (ERM)
        DRV2605L_LIBRARY_E     = 5, // TS2200 Library E (ERM)
        DRV2605L_LIBRARY_LRA   = 6, // Libreria LRA (closed-loop)
        DRV2605L_LIBRARY_F     = 7, // TS2200 Library F (ERM)
    } drv2605l_library_t;

    /**
     * @brief Definisce gli slot della sequenza.
     */
    typedef enum {
        DRV2605L_SLOT_1 = 0,
        DRV2605L_SLOT_2 = 1,
        DRV2605L_SLOT_3 = 2,
        DRV2605L_SLOT_4 = 3,
        DRV2605L_SLOT_5 = 4,
        DRV2605L_SLOT_6 = 5,
        DRV2605L_SLOT_7 = 6,
        DRV2605L_SLOT_8 = 7,
    } drv2605l_slot_t;

    /**
     * @brief Definisce il tipo di attuatore.
     */
    typedef enum {
        DRV2605L_ACTUATOR_ERM = 0, // ERM: Eccentric Rotating Mass
        DRV2605L_ACTUATOR_LRA = 1, // LRA: Linear Resonant Actuator
    } drv2605l_actuator_t;

    /**
     * @brief Definisce il fattore di frenata in closed-loop.
     */
    typedef enum {
        DRV2605L_BRAKE_FACTOR_1X       = 0,
        DRV2605L_BRAKE_FACTOR_2X       = 1,
        DRV2605L_BRAKE_FACTOR_3X       = 2,
        DRV2605L_BRAKE_FACTOR_4X       = 3,
        DRV2605L_BRAKE_FACTOR_6X       = 4,
        DRV2605L_BRAKE_FACTOR_8X       = 5,
        DRV2605L_BRAKE_FACTOR_16X      = 6,
        DRV2605L_BRAKE_FACTOR_DISABLED = 7,
    } drv2605l_brake_factor_t;

    /**
     * @brief Definisce il guadagno del loop di retroazione.
     */
    typedef enum {
        DRV2605L_LOOP_GAIN_LOW       = 0,
        DRV2605L_LOOP_GAIN_MEDIUM    = 1,
        DRV2605L_LOOP_GAIN_HIGH      = 2,
        DRV2605L_LOOP_GAIN_VERY_HIGH = 3,
    } drv2605l_loop_gain_t;

    /**
     * @brief Definisce il guadagno del back-EMF.
     */
    typedef enum {
        DRV2605L_BEMF_GAIN_ERM_0_255X  = 0, // ERM: 0.255x
        DRV2605L_BEMF_GAIN_ERM_0_7875X = 1, // ERM: 0.7875x
        DRV2605L_BEMF_GAIN_ERM_1_365X  = 2, // ERM: 1.365x
        DRV2605L_BEMF_GAIN_ERM_3_0X    = 3, // ERM: 3.0x
        DRV2605L_BEMF_GAIN_LRA_3_75X   = 0, // LRA: 3.75x
        DRV2605L_BEMF_GAIN_LRA_7_5X    = 1, // LRA: 7.5x
        DRV2605L_BEMF_GAIN_LRA_15X     = 2, // LRA: 15x
        DRV2605L_BEMF_GAIN_LRA_22_5X   = 3, // LRA: 22.5x
    } drv2605l_bemf_gain_t;

    /**
     * @brief Definisce il tempo di campionamento dell'auto-risonanza LRA.
     */
    typedef enum {
        DRV2605L_SAMPLE_TIME_150_US = 0,
        DRV2605L_SAMPLE_TIME_200_US = 1,
        DRV2605L_SAMPLE_TIME_250_US = 2,
        DRV2605L_SAMPLE_TIME_300_US = 3,
    } drv2605l_sample_time_t;

    /**
     * @brief Definisce il tempo di blanking del back-EMF.
     */
    typedef enum {
        DRV2605L_BLANKING_TIME_ERM_45_US  = 0,
        DRV2605L_BLANKING_TIME_ERM_75_US  = 1,
        DRV2605L_BLANKING_TIME_ERM_150_US = 2,
        DRV2605L_BLANKING_TIME_ERM_225_US = 3,
        DRV2605L_BLANKING_TIME_LRA_15_US  = 0,
        DRV2605L_BLANKING_TIME_LRA_25_US  = 1,
        DRV2605L_BLANKING_TIME_LRA_50_US  = 2,
        DRV2605L_BLANKING_TIME_LRA_75_US  = 3,
        DRV2605L_BLANKING_TIME_LRA_90_US  = 4,
        DRV2605L_BLANKING_TIME_LRA_105_US = 5,
        DRV2605L_BLANKING_TIME_LRA_120_US = 6,
        DRV2605L_BLANKING_TIME_LRA_135_US = 7,
        DRV2605L_BLANKING_TIME_LRA_150_US = 8,
        DRV2605L_BLANKING_TIME_LRA_165_US = 9,
        DRV2605L_BLANKING_TIME_LRA_180_US = 10,
        DRV2605L_BLANKING_TIME_LRA_195_US = 11,
        DRV2605L_BLANKING_TIME_LRA_210_US = 12,
        DRV2605L_BLANKING_TIME_LRA_235_US = 13,
        DRV2605L_BLANKING_TIME_LRA_260_US = 14,
        DRV2605L_BLANKING_TIME_LRA_285_US = 15,
    } drv2605l_blanking_time_t;

    /**
     * @brief Definisce il tempo di dissipazione della corrente.
     */
    typedef enum {
        DRV2605L_IDISS_TIME_ERM_45_US  = 0,
        DRV2605L_IDISS_TIME_ERM_75_US  = 1,
        DRV2605L_IDISS_TIME_ERM_150_US = 2,
        DRV2605L_IDISS_TIME_ERM_225_US = 3,
        DRV2605L_IDISS_TIME_LRA_15_US  = 0,
        DRV2605L_IDISS_TIME_LRA_25_US  = 1,
        DRV2605L_IDISS_TIME_LRA_50_US  = 2,
        DRV2605L_IDISS_TIME_LRA_75_US  = 3,
        DRV2605L_IDISS_TIME_LRA_90_US  = 4,
        DRV2605L_IDISS_TIME_LRA_105_US = 5,
        DRV2605L_IDISS_TIME_LRA_120_US = 6,
        DRV2605L_IDISS_TIME_LRA_135_US = 7,
        DRV2605L_IDISS_TIME_LRA_150_US = 8,
        DRV2605L_IDISS_TIME_LRA_165_US = 9,
        DRV2605L_IDISS_TIME_LRA_180_US = 10,
        DRV2605L_IDISS_TIME_LRA_195_US = 11,
        DRV2605L_IDISS_TIME_LRA_210_US = 12,
        DRV2605L_IDISS_TIME_LRA_235_US = 13,
        DRV2605L_IDISS_TIME_LRA_260_US = 14,
        DRV2605L_IDISS_TIME_LRA_285_US = 15,
    } drv2605l_idiss_time_t;

    /**
     * @brief Definisce la soglia del noise gate.
     */
    typedef enum {
        DRV2605L_NOISE_GATE_DISABLED  = 0,
        DRV2605L_NOISE_GATE_2_PERCENT = 1,
        DRV2605L_NOISE_GATE_4_PERCENT = 2,
        DRV2605L_NOISE_GATE_8_PERCENT = 3,
    } drv2605l_noise_gate_t;

    /**
     * @brief Definisce il tempo minimo di rilevamento dello zero crossing.
     */
    typedef enum {
        DRV2605L_ZERO_CROSSING_100_US = 0,
        DRV2605L_ZERO_CROSSING_200_US = 1,
        DRV2605L_ZERO_CROSSING_300_US = 2,
        DRV2605L_ZERO_CROSSING_390_US = 3,
    } drv2605l_zero_crossing_t;

    /**
     * @brief Definisce la durata della calibrazione automatica.
     */
    typedef enum {
        DRV2605L_CALIBRATION_TIME_150_350_MS   = 0, // [150, 350] ms
        DRV2605L_CALIBRATION_TIME_250_450_MS   = 1, // [250, 450] ms
        DRV2605L_CALIBRATION_TIME_500_700_MS   = 2, // [500, 700] ms
        DRV2605L_CALIBRATION_TIME_1000_1200_MS = 3, // [1000, 1200] ms
    } drv2605l_calibration_time_t;

    /**
     * @brief Definisce il numero di tentativi prima del passaggio automatico all'open-loop.
     */
    typedef enum {
        DRV2605L_AUTO_OPEN_LOOP_COUNT_3 = 0,
        DRV2605L_AUTO_OPEN_LOOP_COUNT_4 = 1,
        DRV2605L_AUTO_OPEN_LOOP_COUNT_5 = 2,
        DRV2605L_AUTO_OPEN_LOOP_COUNT_6 = 3,
    } drv2605l_auto_open_loop_count_t;

    /**
     * @brief Definisce l'intervallo di riproduzione degli effetti.
     */
    typedef enum {
        DRV2605L_PLAYBACK_INTERVAL_5_MS = 0,
        DRV2605L_PLAYBACK_INTERVAL_1_MS = 1,
    } drv2605l_playback_interval_t;

    /**
     * @brief Definisce il tempo di rilevamento del picco Audio-to-Vibe.
     */
    typedef enum {
        DRV2605L_AUDIO_PEAK_TIME_10_MS = 0,
        DRV2605L_AUDIO_PEAK_TIME_20_MS = 1,
        DRV2605L_AUDIO_PEAK_TIME_30_MS = 2,
        DRV2605L_AUDIO_PEAK_TIME_40_MS = 3,
    } drv2605l_audio_peak_time_t;

    /**
     * @brief Definisce la frequenza del filtro passa-basso Audio-to-Vibe.
     */
    typedef enum {
        DRV2605L_AUDIO_FILTER_100_HZ = 0,
        DRV2605L_AUDIO_FILTER_125_HZ = 1,
        DRV2605L_AUDIO_FILTER_150_HZ = 2,
        DRV2605L_AUDIO_FILTER_200_HZ = 3,
    } drv2605l_audio_filter_t;

    /**
     * @brief Definisce gli effetti delle librerie. Il numero indica l'intensità in percentuale.
     */
    typedef enum {
        DRV2605L_EFFECT_STOP                                          = 0,
        DRV2605L_EFFECT_STRONG_CLICK_100                              = 1,
        DRV2605L_EFFECT_STRONG_CLICK_60                               = 2,
        DRV2605L_EFFECT_STRONG_CLICK_30                               = 3,
        DRV2605L_EFFECT_SHARP_CLICK_100                               = 4,
        DRV2605L_EFFECT_SHARP_CLICK_60                                = 5,
        DRV2605L_EFFECT_SHARP_CLICK_30                                = 6,
        DRV2605L_EFFECT_SOFT_BUMP_100                                 = 7,
        DRV2605L_EFFECT_SOFT_BUMP_60                                  = 8,
        DRV2605L_EFFECT_SOFT_BUMP_30                                  = 9,
        DRV2605L_EFFECT_DOUBLE_CLICK_100                              = 10,
        DRV2605L_EFFECT_DOUBLE_CLICK_60                               = 11,
        DRV2605L_EFFECT_TRIPLE_CLICK_100                              = 12,
        DRV2605L_EFFECT_SOFT_FUZZ_60                                  = 13,
        DRV2605L_EFFECT_STRONG_BUZZ_100                               = 14,
        DRV2605L_EFFECT_ALERT_750_MS_100                              = 15,
        DRV2605L_EFFECT_ALERT_1000_MS_100                             = 16,
        DRV2605L_EFFECT_STRONG_CLICK_1_100                            = 17,
        DRV2605L_EFFECT_STRONG_CLICK_2_80                             = 18,
        DRV2605L_EFFECT_STRONG_CLICK_3_60                             = 19,
        DRV2605L_EFFECT_STRONG_CLICK_4_30                             = 20,
        DRV2605L_EFFECT_MEDIUM_CLICK_1_100                            = 21,
        DRV2605L_EFFECT_MEDIUM_CLICK_2_80                             = 22,
        DRV2605L_EFFECT_MEDIUM_CLICK_3_60                             = 23,
        DRV2605L_EFFECT_SHARP_TICK_1_100                              = 24,
        DRV2605L_EFFECT_SHARP_TICK_2_80                               = 25,
        DRV2605L_EFFECT_SHARP_TICK_3_60                               = 26,
        DRV2605L_EFFECT_SHORT_DOUBLE_CLICK_STRONG_1_100               = 27,
        DRV2605L_EFFECT_SHORT_DOUBLE_CLICK_STRONG_2_80                = 28,
        DRV2605L_EFFECT_SHORT_DOUBLE_CLICK_STRONG_3_60                = 29,
        DRV2605L_EFFECT_SHORT_DOUBLE_CLICK_STRONG_4_30                = 30,
        DRV2605L_EFFECT_SHORT_DOUBLE_CLICK_MEDIUM_1_100               = 31,
        DRV2605L_EFFECT_SHORT_DOUBLE_CLICK_MEDIUM_2_80                = 32,
        DRV2605L_EFFECT_SHORT_DOUBLE_CLICK_MEDIUM_3_60                = 33,
        DRV2605L_EFFECT_SHORT_DOUBLE_SHARP_TICK_1_100                 = 34,
        DRV2605L_EFFECT_SHORT_DOUBLE_SHARP_TICK_2_80                  = 35,
        DRV2605L_EFFECT_SHORT_DOUBLE_SHARP_TICK_3_60                  = 36,
        DRV2605L_EFFECT_LONG_DOUBLE_SHARP_CLICK_STRONG_1_100          = 37,
        DRV2605L_EFFECT_LONG_DOUBLE_SHARP_CLICK_STRONG_2_80           = 38,
        DRV2605L_EFFECT_LONG_DOUBLE_SHARP_CLICK_STRONG_3_60           = 39,
        DRV2605L_EFFECT_LONG_DOUBLE_SHARP_CLICK_STRONG_4_30           = 40,
        DRV2605L_EFFECT_LONG_DOUBLE_SHARP_CLICK_MEDIUM_1_100          = 41,
        DRV2605L_EFFECT_LONG_DOUBLE_SHARP_CLICK_MEDIUM_2_80           = 42,
        DRV2605L_EFFECT_LONG_DOUBLE_SHARP_CLICK_MEDIUM_3_60           = 43,
        DRV2605L_EFFECT_LONG_DOUBLE_SHARP_TICK_1_100                  = 44,
        DRV2605L_EFFECT_LONG_DOUBLE_SHARP_TICK_2_80                   = 45,
        DRV2605L_EFFECT_LONG_DOUBLE_SHARP_TICK_3_60                   = 46,
        DRV2605L_EFFECT_BUZZ_1_100                                    = 47,
        DRV2605L_EFFECT_BUZZ_2_80                                     = 48,
        DRV2605L_EFFECT_BUZZ_3_60                                     = 49,
        DRV2605L_EFFECT_BUZZ_4_40                                     = 50,
        DRV2605L_EFFECT_BUZZ_5_20                                     = 51,
        DRV2605L_EFFECT_PULSING_STRONG_1_100                          = 52,
        DRV2605L_EFFECT_PULSING_STRONG_2_60                           = 53,
        DRV2605L_EFFECT_PULSING_MEDIUM_1_100                          = 54,
        DRV2605L_EFFECT_PULSING_MEDIUM_2_60                           = 55,
        DRV2605L_EFFECT_PULSING_SHARP_1_100                           = 56,
        DRV2605L_EFFECT_PULSING_SHARP_2_60                            = 57,
        DRV2605L_EFFECT_TRANSITION_CLICK_1_100                        = 58,
        DRV2605L_EFFECT_TRANSITION_CLICK_2_80                         = 59,
        DRV2605L_EFFECT_TRANSITION_CLICK_3_60                         = 60,
        DRV2605L_EFFECT_TRANSITION_CLICK_4_40                         = 61,
        DRV2605L_EFFECT_TRANSITION_CLICK_5_20                         = 62,
        DRV2605L_EFFECT_TRANSITION_CLICK_6_10                         = 63,
        DRV2605L_EFFECT_TRANSITION_HUM_1_100                          = 64,
        DRV2605L_EFFECT_TRANSITION_HUM_2_80                           = 65,
        DRV2605L_EFFECT_TRANSITION_HUM_3_60                           = 66,
        DRV2605L_EFFECT_TRANSITION_HUM_4_40                           = 67,
        DRV2605L_EFFECT_TRANSITION_HUM_5_20                           = 68,
        DRV2605L_EFFECT_TRANSITION_HUM_6_10                           = 69,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_LONG_SMOOTH_1_100_TO_0   = 70,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_LONG_SMOOTH_2_100_TO_0   = 71,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_MEDIUM_SMOOTH_1_100_TO_0 = 72,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_MEDIUM_SMOOTH_2_100_TO_0 = 73,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_SHORT_SMOOTH_1_100_TO_0  = 74,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_SHORT_SMOOTH_2_100_TO_0  = 75,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_LONG_SHARP_1_100_TO_0    = 76,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_LONG_SHARP_2_100_TO_0    = 77,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_MEDIUM_SHARP_1_100_TO_0  = 78,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_MEDIUM_SHARP_2_100_TO_0  = 79,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_SHORT_SHARP_1_100_TO_0   = 80,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_SHORT_SHARP_2_100_TO_0   = 81,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_LONG_SMOOTH_1_0_TO_100     = 82,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_LONG_SMOOTH_2_0_TO_100     = 83,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_MEDIUM_SMOOTH_1_0_TO_100   = 84,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_MEDIUM_SMOOTH_2_0_TO_100   = 85,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_SHORT_SMOOTH_1_0_TO_100    = 86,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_SHORT_SMOOTH_2_0_TO_100    = 87,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_LONG_SHARP_1_0_TO_100      = 88,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_LONG_SHARP_2_0_TO_100      = 89,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_MEDIUM_SHARP_1_0_TO_100    = 90,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_MEDIUM_SHARP_2_0_TO_100    = 91,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_SHORT_SHARP_1_0_TO_100     = 92,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_SHORT_SHARP_2_0_TO_100     = 93,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_LONG_SMOOTH_1_50_TO_0    = 94,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_LONG_SMOOTH_2_50_TO_0    = 95,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_MEDIUM_SMOOTH_1_50_TO_0  = 96,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_MEDIUM_SMOOTH_2_50_TO_0  = 97,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_SHORT_SMOOTH_1_50_TO_0   = 98,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_SHORT_SMOOTH_2_50_TO_0   = 99,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_LONG_SHARP_1_50_TO_0     = 100,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_LONG_SHARP_2_50_TO_0     = 101,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_MEDIUM_SHARP_1_50_TO_0   = 102,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_MEDIUM_SHARP_2_50_TO_0   = 103,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_SHORT_SHARP_1_50_TO_0    = 104,
        DRV2605L_EFFECT_TRANSITION_RAMP_DOWN_SHORT_SHARP_2_50_TO_0    = 105,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_LONG_SMOOTH_1_0_TO_50      = 106,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_LONG_SMOOTH_2_0_TO_50      = 107,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_MEDIUM_SMOOTH_1_0_TO_50    = 108,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_MEDIUM_SMOOTH_2_0_TO_50    = 109,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_SHORT_SMOOTH_1_0_TO_50     = 110,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_SHORT_SMOOTH_2_0_TO_50     = 111,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_LONG_SHARP_1_0_TO_50       = 112,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_LONG_SHARP_2_0_TO_50       = 113,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_MEDIUM_SHARP_1_0_TO_50     = 114,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_MEDIUM_SHARP_2_0_TO_50     = 115,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_SHORT_SHARP_1_0_TO_50      = 116,
        DRV2605L_EFFECT_TRANSITION_RAMP_UP_SHORT_SHARP_2_0_TO_50      = 117,
        DRV2605L_EFFECT_LONG_BUZZ_FOR_PROGRAMMATIC_STOPPING_100       = 118,
        DRV2605L_EFFECT_SMOOTH_HUM_1_50                               = 119,
        DRV2605L_EFFECT_SMOOTH_HUM_2_40                               = 120,
        DRV2605L_EFFECT_SMOOTH_HUM_3_30                               = 121,
        DRV2605L_EFFECT_SMOOTH_HUM_4_20                               = 122,
        DRV2605L_EFFECT_SMOOTH_HUM_5_10                               = 123,
    } drv2605l_effect_t;

    /**
     * @brief Definisce le firme delle funzioni che ogni platform deve implementare.
     */
    typedef drv2605l_err_t (*drv2605l_read_register_t)(
        void *context,
        const uint8_t reg,
        const uint8_t length,
        uint8_t *data
    );

    typedef drv2605l_err_t (*drv2605l_write_register_t)(
        void *context,
        const uint8_t reg,
        const uint8_t length,
        const uint8_t *data
    );

    typedef void (*drv2605l_time_delay_t)(const uint32_t ms);

    /**
     * @brief Definisce le funzioni della platform usate dal core per comunicare con l'hardware.
     */
    typedef struct {
        drv2605l_read_register_t i2c_read;
        drv2605l_write_register_t i2c_write;
        drv2605l_time_delay_t delay_ms;
    } drv2605l_platform_t;

    /**
     * @brief Definisce la struttura del dispositivo. Il core non conosce l'hardware: ogni platform
     * li definisce nella propria struttura, a cui punta context.
     */
    struct drv2605l_t {
        void *context;                       // Puntatore ai dati della platform
        const drv2605l_platform_t *platform; // Puntatore alla struttura platform
    };

    /**
     * @brief Definisce i campi del registro di stato.
     */
    typedef struct {
        uint8_t device_id;   // Identificativo del dispositivo
        uint8_t diag_result; // Esito calibrazione o diagnostica
        uint8_t over_temp;   // Allarme sovratemperatura
        uint8_t oc_detect;   // Allarme sovracorrente
    } drv2605l_status_t;

    /**
     * @brief Definisce i campi della configurazione del dispositivo DRV2605L.
     */
    typedef struct {
        uint8_t rated_voltage;
        uint8_t overdrive_clamp;
        drv2605l_actuator_t actuator;
        drv2605l_brake_factor_t brake_factor;
        drv2605l_loop_gain_t loop_gain;
        uint8_t startup_boost;
        uint8_t ac_couple;
        uint8_t drive_time;
        uint8_t bidir_input;
        uint8_t brake_stabilizer;
        drv2605l_sample_time_t sample_time;
        drv2605l_blanking_time_t blanking_time;
        drv2605l_idiss_time_t idiss_time;
        drv2605l_noise_gate_t noise_gate;
        uint8_t erm_open_loop;
        uint8_t supply_compensation;
        uint8_t rtp_format;
        uint8_t lra_drive_mode;
        uint8_t analog_input;
        uint8_t lra_open_loop;
        drv2605l_zero_crossing_t zero_crossing;
        drv2605l_calibration_time_t calibration_time;
        drv2605l_auto_open_loop_count_t auto_open_loop_count;
        uint8_t lra_auto_open_loop;
        drv2605l_playback_interval_t playback_interval;
        uint8_t lra_open_loop_period;
    } drv2605l_config_t;

    /**
     * @brief Definisce i campi della calibrazione.
     */
    typedef struct {
        uint8_t compensation;
        uint8_t bemf;
        drv2605l_bemf_gain_t bemf_gain;
    } drv2605l_calibration_t;

    /**
     * @brief Definisce un elemento della sequenza che può essere un effetto oppure una pausa.
     */
    typedef struct {
        drv2605l_effect_t effect;
        uint16_t delay_ms;
    } drv2605l_sequence_item_t;

    /**
     * @brief Inizializza il core del dispositivo DRV2605L.
     *
     * Verifica le funzioni della platform, controlla che l'ID del dispositivo corrisponda
     * al DRV2605L, esegue il reset e imposta la modalità trigger interno. Il reset riporta
     * tutti i registri ai valori di default, compresa la calibrazione, che va impostata
     * dopo. Deve essere chiamata prima di tutte le altre funzioni, che non verificano la
     * platform. Se il pin EN è collegato a un GPIO, va portato alto almeno 250 us prima.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C o dispositivo sconosciuto.
     * @retval DRV2605L_ERR_TIMEOUT       Il reset non è terminato entro il tempo previsto.
     */
    drv2605l_err_t drv2605l_init_core(drv2605l_t *device);

    /**
     * @brief Esegue il reset software del dispositivo.
     *
     * Reimposta tutti i registri ai valori di default ed entra in
     * standby. Viene già eseguito dall'init del core: dopo un reset
     * successivo va riscritta la configurazione e si esce dallo standby.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_TIMEOUT       Il reset non è terminato entro il tempo previsto.
     */
    drv2605l_err_t drv2605l_reset(const drv2605l_t *device);

    /**
     * @brief Ottiene lo stato del dispositivo.
     *
     * La lettura azzera i flag diag_result e over_temp.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] status                 Campi del registro di stato.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_status(const drv2605l_t *device, drv2605l_status_t *status);

    /**
     * @brief Ottiene lo stato di standby del dispositivo.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] standby                Stato di standby (0: attivo, 1: standby).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_standby(const drv2605l_t *device, uint8_t *standby);

    /**
     * @brief Imposta lo stato di standby del dispositivo.
     *
     * Entrare in standby interrompe la riproduzione in corso.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] standby                 Stato di standby (0: attivo, 1: standby).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_standby(const drv2605l_t *device, const uint8_t standby);

    /**
     * @brief Ottiene la modalità in cui è il dispositivo.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] mode                   Modalità di funzionamento [0, 7].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_mode(const drv2605l_t *device, drv2605l_mode_t *mode);

    /**
     * @brief Imposta la modalità in cui è il dispositivo.
     *
     * Con la modalità trigger esterno, la funzione verifica che la
     * libreria selezionata sia compatibile con la configurazione.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] mode                    Modalità di funzionamento [0, 7].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Libreria incompatibile con la configurazione.
     */
    drv2605l_err_t drv2605l_set_mode(const drv2605l_t *device, const drv2605l_mode_t mode);

    /**
     * @brief Ottiene la configurazione del dispositivo senza i valori della calibrazione.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] config                 Configurazione del dispositivo.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_config(const drv2605l_t *device, drv2605l_config_t *config);

    /**
     * @brief Scrive la configurazione del dispositivo.
     *
     * Ogni campo è validato prima della scrittura. I valori della calibrazione rimangono
     * invariati, mentre la programmazione della memoria OTP non viene mai avviata.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] config                  Configurazione del dispositivo.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_config(const drv2605l_t *device, const drv2605l_config_t *config);

    /**
     * @brief Avvia la riproduzione della sequenza impostata con drv2605l_set_sequence.
     *
     * Disponibile solo in modalità trigger interno. La funzione ritorna subito, senza attendere
     * la fine della riproduzione. Usare drv2605l_wait_playback per attendere.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Standby, modalità non supportata o libreria incompatibile.
     */
    drv2605l_err_t drv2605l_play_sequence(const drv2605l_t *device);

    /**
     * @brief Interrompe la riproduzione in corso.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_stop(const drv2605l_t *device);

    /**
     * @brief Verifica lo stato della riproduzione.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] playing                Stato della riproduzione (0: ferma, 1: in corso).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_is_playing(const drv2605l_t *device, uint8_t *playing);

    /**
     * @brief Attende la fine della riproduzione.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] timeout_ms              Tempo massimo di attesa in ms.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_TIMEOUT       Riproduzione non terminata entro il tempo massimo.
     */
    drv2605l_err_t drv2605l_wait_playback(const drv2605l_t *device, const uint32_t timeout_ms);

    /**
     * @brief Riproduce un singolo effetto della libreria.
     *
     * Scrive l'effetto nel primo slot e il terminatore nel secondo, poi avvia la riproduzione.
     * La funzione ritorna subito, senza attendere la fine della riproduzione.
     * Usare drv2605l_wait_playback per attendere.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] effect                  Effetto da riprodurre [1, 123].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Standby, modalità non supportata o libreria incompatibile.
     */
    drv2605l_err_t drv2605l_play_effect(const drv2605l_t *device, const drv2605l_effect_t effect);

    /**
     * @brief Ottiene la libreria degli effetti.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] library                ID della libreria [0, 7].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_library(const drv2605l_t *device, drv2605l_library_t *library);

    /**
     * @brief Imposta la libreria degli effetti.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] library                 ID della libreria [0, 7].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_library(const drv2605l_t *device, const drv2605l_library_t library);

    /**
     * @brief Ottiene lo stato delle uscite verso l'attuatore (alta impedenza).
     *
     * In alta impedenza le uscite OUT+ e OUT- sono scollegate dall'attuatore.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] hi_z                   Uscite (0: collegate, 1: scollegate).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_hi_z(const drv2605l_t *device, uint8_t *hi_z);

    /**
     * @brief Imposta lo scollegamento delle uscite dall'attuatore (alta impedenza).
     *
     * In alta impedenza le uscite OUT+ e OUT- vengono scollegate dall'attuatore, ad
     * esempio per condividerlo con un altro driver. L'effetto è immediato, anche
     * durante una riproduzione, e richiede il dispositivo abilitato. In standby o
     * in shutdown le uscite sono invece collegate a massa tramite 15 kOhm.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] hi_z                    Uscite (0: collegate, 1: scollegate).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_hi_z(const drv2605l_t *device, const uint8_t hi_z);

    /**
     * @brief Ottiene il contenuto di uno slot della sequenza.
     *
     * Uno slot può contenere un effetto oppure una pausa. La pausa ha una risoluzione di 10 ms.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[in]  slot                   Slot della sequenza [0, 7].
     * @param[out] effect                 Effetto [0, 123] (0: pausa/terminatore).
     * @param[out] delay_ms               Pausa in ms [10, 1270] (0: effetto).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_waveform(
        const drv2605l_t *device,
        const drv2605l_slot_t slot,
        drv2605l_effect_t *effect,
        uint16_t *delay_ms
    );

    /**
     * @brief Imposta un effetto in uno slot della sequenza.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] slot                    Slot della sequenza [0, 7].
     * @param[in] effect                  Effetto [0, 123] (0: terminatore).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_waveform_effect(
        const drv2605l_t *device,
        const drv2605l_slot_t slot,
        const drv2605l_effect_t effect
    );

    /**
     * @brief Imposta una pausa in uno slot della sequenza.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] slot                    Slot della sequenza [0, 7].
     * @param[in] delay_ms                Durata della pausa in ms [10, 1270], multiplo di 10.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_waveform_delay(
        const drv2605l_t *device,
        const drv2605l_slot_t slot,
        const uint16_t delay_ms
    );

    /**
     * @brief Ottiene tutti gli elementi della sequenza.
     *
     * Gli elementi successivi alla fine della sequenza hanno entrambi i campi a 0.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] sequence               Elementi della sequenza.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_sequence(
        const drv2605l_t *device,
        drv2605l_sequence_item_t sequence[DRV2605L_SEQUENCE_LENGTH]
    );

    /**
     * @brief Imposta una sequenza di effetti e pause.
     *
     * Ogni elemento è validato e deve contenere un effetto oppure una pausa, non entrambi. Se
     * la sequenza ha meno di 8 elementi, la funzione aggiunge il terminatore dopo l'ultimo.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] sequence                Elementi della sequenza.
     * @param[in] length                  Numero di elementi [1, 8].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_sequence(
        const drv2605l_t *device,
        const drv2605l_sequence_item_t *sequence,
        const uint8_t length
    );

    /**
     * @brief Ottiene il valore di ampiezza del Real-Time Playback.
     *
     * Il valore viene interpretato in base al formato impostato con drv2605l_set_rtp_format.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] value                  Ampiezza: [-127, 127] signed, [0, 255] unsigned.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_rtp(const drv2605l_t *device, int16_t *value);

    /**
     * @brief Imposta il valore di ampiezza del Real-Time Playback.
     *
     * La funzione legge il formato impostato con drv2605l_set_rtp_format e valida il valore di
     * conseguenza. Nella modalità closed-loop unidirezionale è richiesto il formato unsigned.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] value                   Ampiezza: [-127, 127] signed, [0, 255] unsigned.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_rtp(const drv2605l_t *device, const int16_t value);

    /**
     * @brief Ottiene l'offset della fase di overdrive degli effetti della libreria.
     *
     * L'overdrive è la spinta iniziale alla tensione massima che mette rapidamente in
     * movimento l'attuatore. Un offset positivo la allunga, uno negativo la accorcia.
     * Ha effetto solo in open-loop: in closed-loop l'overdrive è automatico.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] offset_ms              Offset in ms: [-640, 635] passo 5, [-128, 127] passo 1.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_overdrive_offset(const drv2605l_t *device, int16_t *offset_ms);

    /**
     * @brief Imposta l'offset della fase di overdrive degli effetti della libreria.
     *
     * L'overdrive è la spinta iniziale alla tensione massima che mette rapidamente in
     * movimento l'attuatore. Un offset positivo la allunga, uno negativo la accorcia.
     * Ha effetto solo in open-loop: in closed-loop l'overdrive è automatico.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] offset_ms               Offset in ms: [-640, 635] passo 5, [-128, 127] passo 1.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_overdrive_offset(const drv2605l_t *device, const int16_t offset_ms);

    /**
     * @brief Ottiene l'offset della fase di sustain positivo degli effetti della libreria.
     *
     * Il sustain positivo è la fase in cui l'attuatore viene pilotato con tensione
     * positiva dopo l'overdrive. Un offset positivo la allunga, uno negativo la accorcia.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] offset_ms              Offset in ms: [-640, 635] passo 5, [-128, 127] passo 1.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_sustain_positive_offset(
        const drv2605l_t *device,
        int16_t *offset_ms
    );

    /**
     * @brief Imposta l'offset della fase di sustain positivo degli effetti della libreria.
     *
     * Il sustain positivo è la fase in cui l'attuatore viene pilotato con tensione
     * positiva dopo l'overdrive. Un offset positivo la allunga, uno negativo la accorcia.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] offset_ms               Offset in ms: [-640, 635] passo 5, [-128, 127] passo 1.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_sustain_positive_offset(
        const drv2605l_t *device,
        const int16_t offset_ms
    );

    /**
     * @brief Ottiene l'offset della fase di sustain negativo degli effetti della libreria.
     *
     * Il sustain negativo è la fase in cui l'attuatore viene pilotato con tensione negativa,
     * esclusa la frenata. Un offset positivo la allunga, uno negativo la accorcia.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] offset_ms              Offset in ms: [-640, 635] passo 5, [-128, 127] passo 1.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_sustain_negative_offset(
        const drv2605l_t *device,
        int16_t *offset_ms
    );

    /**
     * @brief Imposta l'offset della fase di sustain negativo degli effetti della libreria.
     *
     * Il sustain negativo è la fase in cui l'attuatore viene pilotato con tensione negativa,
     * esclusa la frenata. Un offset positivo la allunga, uno negativo la accorcia.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] offset_ms               Offset in ms: [-640, 635] passo 5, [-128, 127] passo 1.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_sustain_negative_offset(
        const drv2605l_t *device,
        const int16_t offset_ms
    );

    /**
     * @brief Ottiene l'offset della fase di frenata degli effetti della libreria.
     *
     * La frenata è la fase finale a tensione inversa che ferma rapidamente
     * l'attuatore. Un offset positivo la allunga, uno negativo la accorcia.
     * Ha effetto solo in open-loop: in closed-loop la frenata è automatica.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] offset_ms              Offset in ms: [-640, 635] passo 5, [-128, 127] passo 1.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_brake_offset(const drv2605l_t *device, int16_t *offset_ms);

    /**
     * @brief Imposta l'offset della fase di frenata degli effetti della libreria.
     *
     * La frenata è la fase finale a tensione inversa che ferma rapidamente
     * l'attuatore. Un offset positivo la allunga, uno negativo la accorcia.
     * Ha effetto solo in open-loop: in closed-loop la frenata è automatica.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] offset_ms               Offset in ms: [-640, 635] passo 5, [-128, 127] passo 1.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_brake_offset(const drv2605l_t *device, const int16_t offset_ms);

    /**
     * @brief Configura il dispositivo in modalità Audio-to-Vibe.
     *
     * La funzione imposta la modalità Audio-to-Vibe, abilita
     * l'accoppiamento AC e seleziona l'ingresso analogico sul pin IN/TRIG.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_setup_audio_to_vibe(const drv2605l_t *device);

    /**
     * @brief Ottiene il tempo di rilevamento del picco Audio-to-Vibe.
     *
     * Indica la finestra di tempo in cui viene rilevato il picco del segnale audio:
     * un tempo più lungo rende la vibrazione più morbida ma più lenta a reagire.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] peak_time              Tempo di rilevamento del picco [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_audio_peak_time(
        const drv2605l_t *device,
        drv2605l_audio_peak_time_t *peak_time
    );

    /**
     * @brief Imposta il tempo di rilevamento del picco Audio-to-Vibe.
     *
     * Indica la finestra di tempo in cui viene rilevato il picco del segnale audio:
     * un tempo più lungo rende la vibrazione più morbida ma più lenta a reagire.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] peak_time               Tempo di rilevamento del picco [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_audio_peak_time(
        const drv2605l_t *device,
        const drv2605l_audio_peak_time_t peak_time
    );

    /**
     * @brief Ottiene la frequenza del filtro passa-basso Audio-to-Vibe.
     *
     * Solo le frequenze audio inferiori alla frequenza del filtro producono vibrazione.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] filter                 Frequenza del filtro [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_audio_filter(
        const drv2605l_t *device,
        drv2605l_audio_filter_t *filter
    );

    /**
     * @brief Imposta la frequenza del filtro passa-basso Audio-to-Vibe.
     *
     * Solo le frequenze audio inferiori alla frequenza del filtro producono vibrazione.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] filter                  Frequenza del filtro [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_audio_filter(
        const drv2605l_t *device,
        const drv2605l_audio_filter_t filter
    );

    /**
     * @brief Ottiene il livello di ingresso minimo Audio-to-Vibe.
     *
     * I segnali con livello inferiore a questo valore vengono ignorati, ad esempio il rumore.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] voltage_v              Livello di ingresso in V picco-picco [0, 1.8].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_audio_min_input(const drv2605l_t *device, float *voltage_v);

    /**
     * @brief Imposta il livello di ingresso minimo Audio-to-Vibe.
     *
     * I segnali con livello inferiore a questo valore vengono ignorati, ad esempio il rumore.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] voltage_v               Livello di ingresso in V picco-picco [0, 1.8].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_audio_min_input(const drv2605l_t *device, const float voltage_v);

    /**
     * @brief Ottiene il livello di ingresso massimo Audio-to-Vibe.
     *
     * Un segnale con questo livello produce l'intensità di uscita massima.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] voltage_v              Livello di ingresso in V picco-picco [0, 1.8].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_audio_max_input(const drv2605l_t *device, float *voltage_v);

    /**
     * @brief Imposta il livello di ingresso massimo Audio-to-Vibe.
     *
     * Un segnale con questo livello produce l'intensità di uscita massima.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] voltage_v               Livello di ingresso in V picco-picco [0, 1.8].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_audio_max_input(const drv2605l_t *device, const float voltage_v);

    /**
     * @brief Ottiene l'intensità di uscita minima Audio-to-Vibe.
     *
     * Indica l'intensità di vibrazione applicata quando il segnale è al livello di ingresso minimo.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] drive_percent          Intensità di uscita in percentuale [0, 100].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_audio_min_drive(const drv2605l_t *device, float *drive_percent);

    /**
     * @brief Imposta l'intensità di uscita minima Audio-to-Vibe.
     *
     * Indica l'intensità di vibrazione applicata quando il segnale è al livello di ingresso minimo.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] drive_percent           Intensità di uscita in percentuale [0, 100].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_audio_min_drive(
        const drv2605l_t *device,
        const float drive_percent
    );

    /**
     * @brief Ottiene l'intensità di uscita massima Audio-to-Vibe.
     *
     * Indica l'intensità di vibrazione applicata quando
     * il segnale è al livello di ingresso massimo.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] drive_percent          Intensità di uscita in percentuale [0, 100].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_audio_max_drive(const drv2605l_t *device, float *drive_percent);

    /**
     * @brief Imposta l'intensità di uscita massima Audio-to-Vibe.
     *
     * Indica l'intensità di vibrazione applicata quando
     * il segnale è al livello di ingresso massimo.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] drive_percent           Intensità di uscita in percentuale [0, 100].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_audio_max_drive(
        const drv2605l_t *device,
        const float drive_percent
    );

    /**
     * @brief Ottiene la tensione nominale di un ERM in closed-loop.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] voltage_v              Tensione nominale media in V [0, 5.40].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Attuatore configurato diverso da ERM.
     */
    drv2605l_err_t drv2605l_get_erm_rated_voltage(const drv2605l_t *device, float *voltage_v);

    /**
     * @brief Imposta la tensione nominale di un ERM in closed-loop.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] voltage_v               Tensione nominale media in V [0, 5.40].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Attuatore configurato diverso da ERM.
     */
    drv2605l_err_t drv2605l_set_erm_rated_voltage(const drv2605l_t *device, const float voltage_v);

    /**
     * @brief Ottiene la tensione nominale di un LRA in closed-loop.
     *
     * La tensione dipende dalla frequenza di risonanza dell'LRA,
     * la quale può essere misurata con drv2605l_get_lra_frequency.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[in]  frequency_hz           Frequenza di risonanza dell'LRA in Hz [125, 300].
     * @param[out] voltage_v              Tensione nominale in V RMS.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Attuatore configurato diverso da LRA.
     */
    drv2605l_err_t drv2605l_get_lra_rated_voltage(
        const drv2605l_t *device,
        const float frequency_hz,
        float *voltage_v
    );

    /**
     * @brief Imposta la tensione nominale di un LRA in closed-loop.
     *
     * La tensione dipende dalla frequenza di risonanza dell'LRA,
     * la quale può essere misurata con drv2605l_get_lra_frequency.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] voltage_v               Tensione nominale in V RMS.
     * @param[in] frequency_hz            Frequenza di risonanza dell'LRA in Hz [125, 300].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Attuatore configurato diverso da LRA.
     */
    drv2605l_err_t drv2605l_set_lra_rated_voltage(
        const drv2605l_t *device,
        const float voltage_v,
        const float frequency_hz
    );

    /**
     * @brief Ottiene la tensione nominale di un ERM in open-loop.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] voltage_v              Tensione nominale media in V [0, 5.50].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Attuatore configurato diverso da ERM.
     */
    drv2605l_err_t drv2605l_get_erm_open_loop_voltage(const drv2605l_t *device, float *voltage_v);

    /**
     * @brief Imposta la tensione nominale di un ERM in open-loop.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] voltage_v               Tensione nominale media in V [0, 5.50].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Attuatore configurato diverso da ERM.
     */
    drv2605l_err_t drv2605l_set_erm_open_loop_voltage(
        const drv2605l_t *device,
        const float voltage_v
    );

    /**
     * @brief Ottiene la tensione nominale di un LRA in open-loop.
     *
     * La tensione dipende dalla frequenza di risonanza dell'LRA,
     * la quale può essere misurata con drv2605l_get_lra_frequency.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[in]  frequency_hz           Frequenza di risonanza dell'LRA in Hz [125, 300].
     * @param[out] voltage_v              Tensione nominale in V RMS.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Attuatore configurato diverso da LRA.
     */
    drv2605l_err_t drv2605l_get_lra_open_loop_voltage(
        const drv2605l_t *device,
        const float frequency_hz,
        float *voltage_v
    );

    /**
     * @brief Imposta la tensione nominale di un LRA in open-loop.
     *
     * La tensione dipende dalla frequenza di risonanza dell'LRA,
     * la quale può essere misurata con drv2605l_get_lra_frequency.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] voltage_v               Tensione nominale in V RMS.
     * @param[in] frequency_hz            Frequenza di risonanza dell'LRA in Hz [125, 300].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Attuatore configurato diverso da LRA.
     */
    drv2605l_err_t drv2605l_set_lra_open_loop_voltage(
        const drv2605l_t *device,
        const float voltage_v,
        const float frequency_hz
    );

    /**
     * @brief Ottiene la tensione massima (overdrive) di un ERM in closed-loop.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] voltage_v              Tensione massima in V.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Attuatore configurato diverso da ERM.
     */
    drv2605l_err_t drv2605l_get_erm_clamp_voltage(const drv2605l_t *device, float *voltage_v);

    /**
     * @brief Imposta la tensione massima (overdrive) di un ERM in closed-loop.
     *
     * Il valore dipende da drive time, tempo di blanking
     * e tempo di dissipazione, che vanno impostati prima.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] voltage_v               Tensione massima in V.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Attuatore configurato diverso da ERM.
     */
    drv2605l_err_t drv2605l_set_erm_clamp_voltage(const drv2605l_t *device, const float voltage_v);

    /**
     * @brief Ottiene la tensione massima (overdrive) di un LRA in closed-loop.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] voltage_v              Tensione massima in V [0, 5.41].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Attuatore configurato diverso da LRA.
     */
    drv2605l_err_t drv2605l_get_lra_clamp_voltage(const drv2605l_t *device, float *voltage_v);

    /**
     * @brief Imposta la tensione massima (overdrive) di un LRA in closed-loop.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] voltage_v               Tensione massima in V [0, 5.41].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Attuatore configurato diverso da LRA.
     */
    drv2605l_err_t drv2605l_set_lra_clamp_voltage(const drv2605l_t *device, const float voltage_v);

    /**
     * @brief Ottiene il tipo di attuatore.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] actuator               Tipo di attuatore (0: ERM, 1: LRA).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_actuator(const drv2605l_t *device, drv2605l_actuator_t *actuator);

    /**
     * @brief Imposta il tipo di attuatore.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] actuator                Tipo di attuatore (0: ERM, 1: LRA).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_actuator(
        const drv2605l_t *device,
        const drv2605l_actuator_t actuator
    );

    /**
     * @brief Ottiene il fattore di frenata in closed-loop.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] brake_factor           Fattore di frenata [0, 7].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_brake_factor(
        const drv2605l_t *device,
        drv2605l_brake_factor_t *brake_factor
    );

    /**
     * @brief Imposta il fattore di frenata in closed-loop.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] brake_factor            Fattore di frenata [0, 7].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_brake_factor(
        const drv2605l_t *device,
        const drv2605l_brake_factor_t brake_factor
    );

    /**
     * @brief Ottiene il guadagno del loop di retroazione.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] loop_gain              Guadagno del loop [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_loop_gain(
        const drv2605l_t *device,
        drv2605l_loop_gain_t *loop_gain
    );

    /**
     * @brief Imposta il guadagno del loop di retroazione.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] loop_gain               Guadagno del loop [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_loop_gain(
        const drv2605l_t *device,
        const drv2605l_loop_gain_t loop_gain
    );

    /**
     * @brief Ottiene il guadagno del back-EMF.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] bemf_gain              Guadagno del back-EMF [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_bemf_gain(
        const drv2605l_t *device,
        drv2605l_bemf_gain_t *bemf_gain
    );

    /**
     * @brief Imposta il guadagno del back-EMF. Questo valore è normalmente calcolato tramite la
     * calibrazione automatica.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] bemf_gain               Guadagno del back-EMF [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_bemf_gain(
        const drv2605l_t *device,
        const drv2605l_bemf_gain_t bemf_gain
    );

    /**
     * @brief Ottiene lo stato dello startup boost.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] startup_boost          Startup boost (0: disabilitato, 1: abilitato).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_startup_boost(const drv2605l_t *device, uint8_t *startup_boost);

    /**
     * @brief Imposta lo stato dello startup boost.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] startup_boost           Startup boost (0: disabilitato, 1: abilitato).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_startup_boost(
        const drv2605l_t *device,
        const uint8_t startup_boost
    );

    /**
     * @brief Ottiene lo stato dell'accoppiamento AC dell'ingresso analogico.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] ac_couple              Accoppiamento AC (0: disabilitato, 1: abilitato).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_ac_couple(const drv2605l_t *device, uint8_t *ac_couple);

    /**
     * @brief Imposta lo stato dell'accoppiamento AC dell'ingresso analogico.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] ac_couple               Accoppiamento AC (0: disabilitato, 1: abilitato).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_ac_couple(const drv2605l_t *device, const uint8_t ac_couple);

    /**
     * @brief Ottiene il drive time.
     *
     * Il passo è di 100 us per LRA e di 200 us per ERM.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] drive_time_us          Drive time in us: [500, 3600] LRA, [1000, 7200] ERM.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_drive_time(const drv2605l_t *device, uint16_t *drive_time_us);

    /**
     * @brief Imposta il drive time.
     *
     * Il passo è di 100 us per LRA e di 200 us per ERM.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] drive_time_us           Drive time in us: [500, 3600] LRA, [1000, 7200] ERM.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_drive_time(const drv2605l_t *device, const uint16_t drive_time_us);

    /**
     * @brief Imposta il drive time di un LRA a partire dalla sua frequenza di risonanza.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] frequency_hz            Frequenza di risonanza dell'LRA in Hz [125, 300].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Attuatore configurato diverso da LRA.
     */
    drv2605l_err_t drv2605l_set_drive_time_from_frequency(
        const drv2605l_t *device,
        const float frequency_hz
    );

    /**
     * @brief Ottiene come vengono interpretati i dati di ingresso.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] bidir_input            Ingresso (0: unidirezionale, 1: bidirezionale).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_bidir_input(const drv2605l_t *device, uint8_t *bidir_input);

    /**
     * @brief Imposta come vengono interpretati i dati di ingresso.
     *
     * La modalità unidirezionale va usata solo in closed-loop
     * e non è compatibile con le librerie di effetti.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] bidir_input             Ingresso (0: unidirezionale, 1: bidirezionale).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_bidir_input(const drv2605l_t *device, const uint8_t bidir_input);

    /**
     * @brief Ottiene lo stato dello stabilizzatore di frenata.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] brake_stabilizer       Stabilizzatore (0: disabilitato, 1: abilitato).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_brake_stabilizer(
        const drv2605l_t *device,
        uint8_t *brake_stabilizer
    );

    /**
     * @brief Imposta lo stato dello stabilizzatore di frenata.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] brake_stabilizer        Stabilizzatore (0: disabilitato, 1: abilitato).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_brake_stabilizer(
        const drv2605l_t *device,
        const uint8_t brake_stabilizer
    );

    /**
     * @brief Ottiene il tempo di campionamento dell'auto-risonanza LRA.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] sample_time            Tempo di campionamento [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_sample_time(
        const drv2605l_t *device,
        drv2605l_sample_time_t *sample_time
    );

    /**
     * @brief Imposta il tempo di campionamento dell'auto-risonanza LRA.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] sample_time             Tempo di campionamento [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_sample_time(
        const drv2605l_t *device,
        const drv2605l_sample_time_t sample_time
    );

    /**
     * @brief Ottiene il tempo di blanking del back-EMF.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] blanking_time          Tempo di blanking: [0, 3] per ERM, [0, 15] per LRA.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_blanking_time(
        const drv2605l_t *device,
        drv2605l_blanking_time_t *blanking_time
    );

    /**
     * @brief Imposta il tempo di blanking del back-EMF.
     *
     * Il valore viene validato in base al tipo di attuatore impostato con drv2605l_set_actuator.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] blanking_time           Tempo di blanking: [0, 3] per ERM, [0, 15] per LRA.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_blanking_time(
        const drv2605l_t *device,
        const drv2605l_blanking_time_t blanking_time
    );

    /**
     * @brief Ottiene il tempo di dissipazione della corrente.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] idiss_time             Tempo di dissipazione: [0, 3] per ERM, [0, 15] per LRA.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_idiss_time(
        const drv2605l_t *device,
        drv2605l_idiss_time_t *idiss_time
    );

    /**
     * @brief Imposta il tempo di dissipazione della corrente.
     *
     * Il valore viene validato in base al tipo di attuatore impostato con drv2605l_set_actuator.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] idiss_time              Tempo di dissipazione: [0, 3] per ERM, [0, 15] per LRA.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_idiss_time(
        const drv2605l_t *device,
        const drv2605l_idiss_time_t idiss_time
    );

    /**
     * @brief Ottiene la soglia del noise gate.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] noise_gate             Soglia del noise gate [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_noise_gate(
        const drv2605l_t *device,
        drv2605l_noise_gate_t *noise_gate
    );

    /**
     * @brief Imposta la soglia del noise gate.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] noise_gate              Soglia del noise gate [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_noise_gate(
        const drv2605l_t *device,
        const drv2605l_noise_gate_t noise_gate
    );

    /**
     * @brief Ottiene il tipo di loop per l'ERM.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] erm_open_loop          Tipo di loop (0: closed-loop, 1: open-loop).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_erm_open_loop(const drv2605l_t *device, uint8_t *erm_open_loop);

    /**
     * @brief Imposta il tipo di loop per l'ERM.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] erm_open_loop           Tipo di loop (0: closed-loop, 1: open-loop).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_erm_open_loop(
        const drv2605l_t *device,
        const uint8_t erm_open_loop
    );

    /**
     * @brief Ottiene lo stato della compensazione della tensione di alimentazione.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] supply_compensation    Compensazione (0: disabilitata, 1: abilitata).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_supply_compensation(
        const drv2605l_t *device,
        uint8_t *supply_compensation
    );

    /**
     * @brief Imposta lo stato della compensazione della tensione di alimentazione.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] supply_compensation     Compensazione (0: disabilitata, 1: abilitata).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_supply_compensation(
        const drv2605l_t *device,
        const uint8_t supply_compensation
    );

    /**
     * @brief Ottiene il formato dei dati Real-Time Playback.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] rtp_format             Formato dei dati (0: signed, 1: unsigned).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_rtp_format(const drv2605l_t *device, uint8_t *rtp_format);

    /**
     * @brief Imposta il formato dei dati Real-Time Playback.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] rtp_format              Formato dei dati (0: signed, 1: unsigned).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_rtp_format(const drv2605l_t *device, const uint8_t rtp_format);

    /**
     * @brief Ottiene la modalità di pilotaggio dell'LRA.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] lra_drive_mode         Aggiornamenti dell'ampiezza per ciclo (0: uno, 1: due).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_lra_drive_mode(const drv2605l_t *device, uint8_t *lra_drive_mode);

    /**
     * @brief Imposta la modalità di pilotaggio dell'LRA.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] lra_drive_mode          Aggiornamenti dell'ampiezza per ciclo (0: uno, 1: due).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_lra_drive_mode(
        const drv2605l_t *device,
        const uint8_t lra_drive_mode
    );

    /**
     * @brief Ottiene il tipo di ingresso del pin IN/TRIG.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] analog_input           Tipo di ingresso (0: PWM, 1: analogico).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_analog_input(const drv2605l_t *device, uint8_t *analog_input);

    /**
     * @brief Imposta il tipo di ingresso del pin IN/TRIG.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] analog_input            Tipo di ingresso (0: PWM, 1: analogico).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_analog_input(const drv2605l_t *device, const uint8_t analog_input);

    /**
     * @brief Ottiene il tipo di loop per l'LRA.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] lra_open_loop          Tipo di loop (0: auto-risonanza, 1: open-loop).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_lra_open_loop(const drv2605l_t *device, uint8_t *lra_open_loop);

    /**
     * @brief Imposta il tipo di loop per l'LRA.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] lra_open_loop           Tipo di loop (0: auto-risonanza, 1: open-loop).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_lra_open_loop(
        const drv2605l_t *device,
        const uint8_t lra_open_loop
    );

    /**
     * @brief Ottiene il tempo minimo di rilevamento dello zero crossing.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] zero_crossing          Tempo minimo di rilevamento dello zero crossing [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_zero_crossing(
        const drv2605l_t *device,
        drv2605l_zero_crossing_t *zero_crossing
    );

    /**
     * @brief Imposta il tempo minimo di rilevamento dello zero crossing.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] zero_crossing           Tempo minimo di rilevamento dello zero crossing [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_zero_crossing(
        const drv2605l_t *device,
        const drv2605l_zero_crossing_t zero_crossing
    );

    /**
     * @brief Ottiene la durata della calibrazione automatica.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] calibration_time       Durata della calibrazione [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_calibration_time(
        const drv2605l_t *device,
        drv2605l_calibration_time_t *calibration_time
    );

    /**
     * @brief Imposta la durata della calibrazione automatica.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] calibration_time        Durata della calibrazione [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_calibration_time(
        const drv2605l_t *device,
        const drv2605l_calibration_time_t calibration_time
    );

    /**
     * @brief Ottiene lo stato della memoria OTP.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] programmed             Memoria OTP (0: non programmata, 1: programmata).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_otp_status(const drv2605l_t *device, uint8_t *programmed);

    /**
     * @brief Programma la memoria OTP con i valori attuali di configurazione e calibrazione.
     *
     * Vengono salvati tensione nominale, tensione di clamp, tipo di attuatore,
     * fattore di frenata, guadagno del loop e valori della calibrazione.
     *
     * ATTENZIONE: la memoria OTP può essere programmata una sola volta e
     * l'operazione è irreversibile. Durante la programmazione la tensione
     * di alimentazione (VDD) deve essere compresa tra 4.0 V e 4.4 V.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Memoria OTP già programmata.
     */
    // drv2605l_err_t drv2605l_program_otp(const drv2605l_t *device);

    /**
     * @brief Ottiene il numero di tentativi prima del passaggio automatico all'open-loop.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] auto_open_loop_count   Numero di tentativi [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_auto_open_loop_count(
        const drv2605l_t *device,
        drv2605l_auto_open_loop_count_t *auto_open_loop_count
    );

    /**
     * @brief Imposta il numero di tentativi prima del passaggio automatico all'open-loop.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] auto_open_loop_count    Numero di tentativi [0, 3].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_auto_open_loop_count(
        const drv2605l_t *device,
        const drv2605l_auto_open_loop_count_t auto_open_loop_count
    );

    /**
     * @brief Ottiene lo stato del passaggio automatico all'open-loop dell'LRA.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] lra_auto_open_loop     Passaggio automatico (0: disabilitato, 1: abilitato).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_lra_auto_open_loop(
        const drv2605l_t *device,
        uint8_t *lra_auto_open_loop
    );

    /**
     * @brief Imposta lo stato del passaggio automatico all'open-loop dell'LRA.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] lra_auto_open_loop      Passaggio automatico (0: disabilitato, 1: abilitato).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_lra_auto_open_loop(
        const drv2605l_t *device,
        const uint8_t lra_auto_open_loop
    );

    /**
     * @brief Ottiene l'intervallo di riproduzione degli effetti.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] playback_interval      Intervallo di riproduzione (0: 5 ms, 1: 1 ms).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_playback_interval(
        const drv2605l_t *device,
        drv2605l_playback_interval_t *playback_interval
    );

    /**
     * @brief Imposta l'intervallo di riproduzione degli effetti.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] playback_interval       Intervallo di riproduzione (0: 5 ms, 1: 1 ms).
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_playback_interval(
        const drv2605l_t *device,
        const drv2605l_playback_interval_t playback_interval
    );

    /**
     * @brief Ottiene la frequenza di pilotaggio dell'LRA in open-loop.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] frequency_hz           Frequenza in Hz.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Frequenza non impostata.
     */
    drv2605l_err_t drv2605l_get_lra_open_loop_frequency(
        const drv2605l_t *device,
        float *frequency_hz
    );

    /**
     * @brief Imposta la frequenza di pilotaggio dell'LRA in open-loop.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] frequency_hz            Frequenza di pilotaggio in Hz [125, 300].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_lra_open_loop_frequency(
        const drv2605l_t *device,
        const float frequency_hz
    );

    /**
     * @brief Ottiene la tensione di alimentazione.
     *
     * La lettura è valida solo durante la riproduzione di un effetto.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] voltage_v              Tensione di alimentazione in V [0, 5.6].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_supply_voltage(const drv2605l_t *device, float *voltage_v);

    /**
     * @brief Ottiene il periodo di risonanza misurato dell'LRA.
     *
     * La lettura è valida solo durante la riproduzione di un
     * effetto e non va eseguita con attuatore fermo o in frenata.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] period_us              Periodo in us.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_lra_period(const drv2605l_t *device, float *period_us);

    /**
     * @brief Ottiene la frequenza di risonanza misurata dell'LRA.
     *
     * La lettura è valida solo durante la riproduzione di un
     * effetto e non va eseguita con attuatore fermo o in frenata.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] frequency_hz           Frequenza in Hz.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Nessuna misura disponibile.
     */
    drv2605l_err_t drv2605l_get_lra_frequency(const drv2605l_t *device, float *frequency_hz);

    /**
     * @brief Ottiene la frequenza di pilotaggio dell'LRA in assenza di un back-EMF valido.
     *
     * Questa è la frequenza a cui l'LRA viene pilotato
     * quando scatta il passaggio automatico all'open-loop.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] frequency_hz           Frequenza in Hz.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_INVALID_STATE Attuatore configurato diverso da LRA.
     */
    drv2605l_err_t drv2605l_get_lra_auto_open_loop_frequency(
        const drv2605l_t *device,
        float *frequency_hz
    );

    /**
     * @brief Esegue la calibrazione automatica e restituisce i valori calcolati.
     *
     * Prima di eseguire la calibrazione è necessario configurare tipo di attuatore,
     * tensioni e drive time. La funzione imposta la modalità calibrazione, avvia la
     * procedura, ne attende la fine, legge esito e risultati, poi ripristina la
     * modalità precedente. In caso di timeout la procedura viene interrotta.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[in]  timeout_ms             Tempo massimo di attesa in ms.
     * @param[out] diag_result            Esito della calibrazione (0: riuscita, 1: fallita).
     * @param[out] calibration            Valori della calibrazione calcolati dal dispositivo.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_TIMEOUT       La calibrazione non è terminata entro il tempo massimo.
     */
    drv2605l_err_t drv2605l_run_auto_calibration(
        const drv2605l_t *device,
        const uint32_t timeout_ms,
        uint8_t *diag_result,
        drv2605l_calibration_t *calibration
    );

    /**
     * @brief Ottiene i valori della calibrazione presenti nel dispositivo.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] calibration            Valori della calibrazione.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_calibration(
        const drv2605l_t *device,
        drv2605l_calibration_t *calibration
    );

    /**
     * @brief Scrive i valori della calibrazione nel dispositivo.
     *
     * @param[in] device                  Dispositivo DRV2605L.
     * @param[in] calibration             Valori della calibrazione.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_set_calibration(
        const drv2605l_t *device,
        const drv2605l_calibration_t *calibration
    );

    /**
     * @brief Ottiene il fattore di compensazione della calibrazione.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] factor                 Fattore di compensazione [1, 2].
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_calibration_compensation(const drv2605l_t *device, float *factor);

    /**
     * @brief Ottiene la tensione di back-EMF della calibrazione.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[out] voltage_v              Tensione di back-EMF in V.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     */
    drv2605l_err_t drv2605l_get_calibration_bemf(const drv2605l_t *device, float *voltage_v);

    /**
     * @brief Esegue la diagnostica dell'attuatore.
     *
     * Rileva l'assenza dell'attuatore, un cortocircuito o un back-EMF fuori range.
     * La funzione imposta la modalità diagnostica, avvia la procedura, attende la
     * fine, legge l'esito e ripristina la modalità precedente. In caso di timeout la
     * procedura viene interrotta. Restituisce tutto il registro di stato, perché la
     * lettura ne azzera i flag.
     *
     * @param[in]  device                 Dispositivo DRV2605L.
     * @param[in]  timeout_ms             Tempo massimo di attesa in ms.
     * @param[out] status                 Campi del registro di stato letti al termine.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
     * @retval DRV2605L_ERR_TIMEOUT       La diagnostica non è terminata entro il tempo massimo.
     */
    drv2605l_err_t drv2605l_run_diagnostics(
        const drv2605l_t *device,
        const uint32_t timeout_ms,
        drv2605l_status_t *status
    );

#ifdef __cplusplus
}
#endif

#endif // DRV2605L_CORE_H
