/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2026 Reptaide.
 *
 * Released under the terms of the MIT License.
 * See LICENSE in the root of this repository for the full license text.
 */

#include "drv2605l_core.h"

#include <math.h>

/**
 * @brief Macro che interrompe l'esecuzione in caso di errore.
 */
#define DRV2605L_ERROR_CHECK(func)                                                                 \
    do                                                                                             \
    {                                                                                              \
        drv2605l_err_t err_ = (func);                                                              \
        if (err_ != DRV2605L_ERR_OK)                                                               \
            return err_;                                                                           \
    } while (0)

/**
 * @brief Definizione dei registri.
 */
static const uint8_t REG_STATUS             = 0x00U;
static const uint8_t REG_MODE               = 0x01U;
static const uint8_t REG_RTP_INPUT          = 0x02U;
static const uint8_t REG_LIBRARY_SEL        = 0x03U;
static const uint8_t REG_WAVEFORM_SEQUENCER = 0x04U; // Primo degli 8 slot della sequenza
static const uint8_t REG_GO                 = 0x0CU;
static const uint8_t REG_OVERDRIVE_OFFSET   = 0x0DU;
static const uint8_t REG_SUSTAIN_POS_OFFSET = 0x0EU;
static const uint8_t REG_SUSTAIN_NEG_OFFSET = 0x0FU;
static const uint8_t REG_BRAKE_OFFSET       = 0x10U;
static const uint8_t REG_ATH_CONTROL        = 0x11U;
static const uint8_t REG_ATH_MIN_INPUT      = 0x12U;
static const uint8_t REG_ATH_MAX_INPUT      = 0x13U;
static const uint8_t REG_ATH_MIN_DRIVE      = 0x14U;
static const uint8_t REG_ATH_MAX_DRIVE      = 0x15U;
static const uint8_t REG_RATED_VOLTAGE      = 0x16U;
static const uint8_t REG_OD_CLAMP           = 0x17U;
static const uint8_t REG_CAL_COMP           = 0x18U;
static const uint8_t REG_CAL_BEMF           = 0x19U;
static const uint8_t REG_FEEDBACK           = 0x1AU;
static const uint8_t REG_CONTROL_1          = 0x1BU;
static const uint8_t REG_CONTROL_2          = 0x1CU;
static const uint8_t REG_CONTROL_3          = 0x1DU;
static const uint8_t REG_CONTROL_4          = 0x1EU;
static const uint8_t REG_CONTROL_5          = 0x1FU;
static const uint8_t REG_OL_LRA_PERIOD      = 0x20U;
static const uint8_t REG_VBAT               = 0x21U;
static const uint8_t REG_LRA_PERIOD         = 0x22U;

/**
 * @brief Definizione delle maschere.
 */
// Registro 0x00
static const uint8_t MASK_DEVICE_ID   = 0xE0U; // Bit [5-7]
static const uint8_t MASK_DIAG_RESULT = 0x08U; // Bit 3
static const uint8_t MASK_OVER_TEMP   = 0x02U; // Bit 1
static const uint8_t MASK_OC_DETECT   = 0x01U; // Bit 0

// Registro 0x01
static const uint8_t MASK_DEV_RESET = 0x80U; // Bit 7
static const uint8_t MASK_STANDBY   = 0x40U; // Bit 6
static const uint8_t MASK_MODE      = 0x07U; // Bit [0-2]

// Registro 0x03
static const uint8_t MASK_HI_Z        = 0x10U; // Bit 4
static const uint8_t MASK_LIBRARY_SEL = 0x07U; // Bit [0-2]

// Registri [0x04, 0x0B]
static const uint8_t MASK_WAIT     = 0x80U; // Bit 7
static const uint8_t MASK_WAVEFORM = 0x7FU; // Bit [0-6]

// Registro 0x0C
static const uint8_t MASK_GO = 0x01U; // Bit 0

// Registro 0x11
static const uint8_t MASK_ATH_PEAK_TIME = 0x0CU; // Bit [2-3]
static const uint8_t MASK_ATH_FILTER    = 0x03U; // Bit [0-1]

// Registro 0x1A
static const uint8_t MASK_N_ERM_LRA       = 0x80U; // Bit 7
static const uint8_t MASK_FB_BRAKE_FACTOR = 0x70U; // Bit [4-6]
static const uint8_t MASK_LOOP_GAIN       = 0x0CU; // Bit [2-3]
static const uint8_t MASK_BEMF_GAIN       = 0x03U; // Bit [0-1]

// Registro 0x1B
static const uint8_t MASK_STARTUP_BOOST = 0x80U; // Bit 7
static const uint8_t MASK_AC_COUPLE     = 0x20U; // Bit 5
static const uint8_t MASK_DRIVE_TIME    = 0x1FU; // Bit [0-4]

// Registro 0x1C
static const uint8_t MASK_BIDIR_INPUT       = 0x80U; // Bit 7
static const uint8_t MASK_BRAKE_STABILIZER  = 0x40U; // Bit 6
static const uint8_t MASK_SAMPLE_TIME       = 0x30U; // Bit [4-5]
static const uint8_t MASK_BLANKING_TIME_LOW = 0x0CU; // Bit [2-3] (bit [0-1] del valore)
static const uint8_t MASK_IDISS_TIME_LOW    = 0x03U; // Bit [0-1] (bit [0-1] del valore)

// Registro 0x1D
static const uint8_t MASK_NG_THRESH       = 0xC0U; // Bit [6-7]
static const uint8_t MASK_ERM_OPEN_LOOP   = 0x20U; // Bit 5
static const uint8_t MASK_SUPPLY_COMP_DIS = 0x10U; // Bit 4
static const uint8_t MASK_DATA_FORMAT_RTP = 0x08U; // Bit 3
static const uint8_t MASK_LRA_DRIVE_MODE  = 0x04U; // Bit 2
static const uint8_t MASK_N_PWM_ANALOG    = 0x02U; // Bit 1
static const uint8_t MASK_LRA_OPEN_LOOP   = 0x01U; // Bit 0

// Registro 0x1E
static const uint8_t MASK_ZC_DET_TIME   = 0xC0U; // Bit [6-7]
static const uint8_t MASK_AUTO_CAL_TIME = 0x30U; // Bit [4-5]
static const uint8_t MASK_OTP_STATUS    = 0x04U; // Bit 2
static const uint8_t MASK_OTP_PROGRAM   = 0x01U; // Bit 0

// Registro 0x1F
static const uint8_t MASK_AUTO_OL_CNT        = 0xC0U; // Bit [6-7]
static const uint8_t MASK_LRA_AUTO_OPEN_LOOP = 0x20U; // Bit 5
static const uint8_t MASK_PLAYBACK_INTERVAL  = 0x10U; // Bit 4
static const uint8_t MASK_BLANKING_TIME_HIGH = 0x0CU; // Bit [2-3] (bit [2-3] del valore)
static const uint8_t MASK_IDISS_TIME_HIGH    = 0x03U; // Bit [0-1] (bit [2-3] del valore)

// Registro 0x20
static const uint8_t MASK_OL_LRA_PERIOD = 0x7FU; // Bit [0-6]

/**
 * @brief Legge un byte (8 bit) da un registro del dispositivo, tramite il protocollo I2C.
 *
 * @param[in]  device                 Dispositivo DRV2605L.
 * @param[in]  reg                    Indirizzo del registro.
 * @param[out] data                   Dati da leggere.
 * @retval DRV2605L_ERR_OK            Successo.
 * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
 * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
 */
static drv2605l_err_t read_register_8(const drv2605l_t *device, const uint8_t reg, uint8_t *data)
{
    // Verifica i parametri
    if (!device || !data)
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(device->platform->i2c_read(device->context, reg, 1U, data));

    return DRV2605L_ERR_OK;
}

/**
 * @brief Scrive un byte (8 bit) in un registro del dispositivo, tramite il protocollo I2C.
 *
 * @param[in] device                  Dispositivo DRV2605L.
 * @param[in] reg                     Indirizzo del registro.
 * @param[in] data                    Dati da scrivere.
 * @retval DRV2605L_ERR_OK            Successo.
 * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
 * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
 */
static drv2605l_err_t write_register_8(const drv2605l_t *device, const uint8_t reg, uint8_t data)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(device->platform->i2c_write(device->context, reg, 1U, &data));

    return DRV2605L_ERR_OK;
}

/**
 * @brief Legge, modifica e scrive i bit selezionati di un registro, tramite il protocollo I2C.
 *
 * @param[in] device                  Dispositivo DRV2605L.
 * @param[in] reg                     Indirizzo del registro.
 * @param[in] mask                    Maschera dei bit da modificare.
 * @param[in] value                   Nuovo valore dei bit, già nella loro posizione.
 * @retval DRV2605L_ERR_OK            Successo.
 * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
 * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
 */
static drv2605l_err_t update_register_8(
    const drv2605l_t *device,
    const uint8_t reg,
    const uint8_t mask,
    const uint8_t value
)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(device->platform->i2c_read(device->context, reg, 1U, &reg_val));

    // (reg_val & ~mask) azzera i bit selezionati, (value & mask) mantiene solo i bit selezionati
    reg_val = (reg_val & ~mask) | (value & mask);

    DRV2605L_ERROR_CHECK(device->platform->i2c_write(device->context, reg, 1U, &reg_val));

    return DRV2605L_ERR_OK;
}

/**
 * @brief Legge N registri consecutivi con un'unica transazione I2C.
 *
 * @param[in]  device                 Dispositivo DRV2605L.
 * @param[in]  reg                    Indirizzo del primo registro.
 * @param[in]  length                 Numero di registri da leggere.
 * @param[out] data                   Dati da leggere.
 * @retval DRV2605L_ERR_OK            Successo.
 * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
 * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
 */
static drv2605l_err_t read_register_burst(
    const drv2605l_t *device,
    const uint8_t reg,
    const uint8_t length,
    uint8_t *data
)
{
    // Verifica i parametri
    if (!device || !data || length == 0U)
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(device->platform->i2c_read(device->context, reg, length, data));

    return DRV2605L_ERR_OK;
}

/**
 * @brief Scrive N registri consecutivi con un'unica transazione I2C.
 *
 * @param[in] device                  Dispositivo DRV2605L.
 * @param[in] reg                     Indirizzo del primo registro.
 * @param[in] length                  Numero di registri da scrivere.
 * @param[in] data                    Dati da scrivere.
 * @retval DRV2605L_ERR_OK            Successo.
 * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
 * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
 */
static drv2605l_err_t write_register_burst(
    const drv2605l_t *device,
    const uint8_t reg,
    const uint8_t length,
    const uint8_t *data
)
{
    // Verifica i parametri
    if (!device || !data || length == 0U)
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(device->platform->i2c_write(device->context, reg, length, data));

    return DRV2605L_ERR_OK;
}

/**
 * @brief Verifica che la libreria selezionata sia compatibile con la configurazione.
 *
 * @param[in] device                  Dispositivo DRV2605L.
 * @retval DRV2605L_ERR_OK            Successo.
 * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
 * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
 * @retval DRV2605L_ERR_INVALID_STATE Libreria incompatibile con la configurazione.
 */
static drv2605l_err_t check_library(const drv2605l_t *device)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t library = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_LIBRARY_SEL, &library));
    library &= MASK_LIBRARY_SEL;

    // Legge i registri [0x1A, 0x1D]
    // 0x1A : Registro Feedback Control data[0]
    // 0x1B : Registro Control 1 data[1] (non usato)
    // 0x1C : Registro Control 2 data[2]
    // 0x1D : Registro Control 3 data[3]
    uint8_t data[4] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_FEEDBACK, sizeof(data), data));

    const uint8_t actuator = (data[0] & MASK_N_ERM_LRA) >> 7;

    // Senza libreria non ci sono effetti da riprodurre
    if (library == DRV2605L_LIBRARY_EMPTY)
        return DRV2605L_ERR_INVALID_STATE;

    // Gli effetti delle librerie richiedono l'ingresso bidirezionale
    if (!(data[2] & MASK_BIDIR_INPUT))
        return DRV2605L_ERR_INVALID_STATE;

    // La libreria LRA richiede un LRA, tutte le altre librerie un ERM
    if ((library == DRV2605L_LIBRARY_LRA) != (actuator == DRV2605L_ACTUATOR_LRA))
        return DRV2605L_ERR_INVALID_STATE;

    // La libreria A richiede l'open-loop
    if (library == DRV2605L_LIBRARY_A && !(data[3] & MASK_ERM_OPEN_LOOP))
        return DRV2605L_ERR_INVALID_STATE;

    return DRV2605L_ERR_OK;
}

/**
 * @brief Attende che il bit GO torni a 0 o lo scadere del timeout.
 *
 * @param[in] device                  Dispositivo DRV2605L.
 * @param[in] timeout_ms              Tempo massimo di attesa in ms.
 * @retval DRV2605L_ERR_OK            Successo.
 * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
 * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
 * @retval DRV2605L_ERR_TIMEOUT       Il bit GO non è tornato a 0 entro il tempo massimo.
 */
static drv2605l_err_t wait_go(const drv2605l_t *device, const uint32_t timeout_ms)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val     = 0U;
    uint32_t elapsed_ms = 0U;

    do
    {
        DRV2605L_ERROR_CHECK(read_register_8(device, REG_GO, &reg_val));

        // Bit GO tornato a 0
        if (!(reg_val & MASK_GO))
            return DRV2605L_ERR_OK;

        device->platform->delay_ms(1U);

    } while (elapsed_ms++ < timeout_ms);

    return DRV2605L_ERR_TIMEOUT;
}

/**
 * @brief Ottiene l'offset di una fase degli effetti in ms.
 *
 * @param[in]  device                 Dispositivo DRV2605L.
 * @param[in]  reg                    Registro dell'offset.
 * @param[out] offset_ms              Offset in ms.
 * @retval DRV2605L_ERR_OK            Successo.
 * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
 * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
 */
static drv2605l_err_t get_offset(const drv2605l_t *device, const uint8_t reg, int16_t *offset_ms)
{
    // Verifica i parametri
    if (!device || !offset_ms)
        return DRV2605L_ERR_INVALID_ARG;

    // Il passo dell'offset è l'intervallo di riproduzione (0: 5 ms, 1: 1 ms)
    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_5, &reg_val));

    const int16_t step_ms = (reg_val & MASK_PLAYBACK_INTERVAL) ? 1 : 5;

    // Il registro contiene il numero di passi come intero con segno
    reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, reg, &reg_val));

    *offset_ms = (int16_t)((int8_t)reg_val * step_ms);

    return DRV2605L_ERR_OK;
}

/**
 * @brief Imposta l'offset di una fase degli effetti in ms.
 *
 * @param[in] device                  Dispositivo DRV2605L.
 * @param[in] reg                     Registro dell'offset.
 * @param[in] offset_ms               Offset in ms, multiplo del passo impostato.
 * @retval DRV2605L_ERR_OK            Successo.
 * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
 * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
 */
static drv2605l_err_t set_offset(
    const drv2605l_t *device,
    const uint8_t reg,
    const int16_t offset_ms
)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    // Il passo dell'offset è l'intervallo di riproduzione (0: 5 ms, 1: 1 ms)
    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_5, &reg_val));

    const int16_t step_ms = (reg_val & MASK_PLAYBACK_INTERVAL) ? 1 : 5;
    const int16_t steps   = (int16_t)(offset_ms / step_ms);

    // L'offset deve essere un multiplo del passo e i passi un intero con segno a 8 bit
    if ((offset_ms % step_ms) != 0 || steps < -128 || steps > 127)
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(write_register_8(device, reg, (uint8_t)steps));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_init_core(drv2605l_t *device)
{
    // Verifica il dispositivo e le funzioni obbligatorie della platform
    if (!device || !device->platform || !device->platform->i2c_read ||
        !device->platform->i2c_write || !device->platform->delay_ms)
        return DRV2605L_ERR_INVALID_ARG;

    // Verifica che l'ID del dispositivo corrisponda al DRV2605L
    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_STATUS, &reg_val));

    if (((reg_val & MASK_DEVICE_ID) >> 5) != DRV2605L_DEVICE_ID)
        return DRV2605L_ERR_FAIL;

    // Il chip resta alimentato tra un avvio e l'altro del microcontrollore: il reset riparte
    // sempre dai valori di default
    DRV2605L_ERROR_CHECK(drv2605l_reset(device));

    // Esce dallo standby e imposta la modalità trigger interno
    DRV2605L_ERROR_CHECK(write_register_8(device, REG_MODE, DRV2605L_MODE_INTERNAL_TRIGGER));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_reset(const drv2605l_t *device)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(write_register_8(device, REG_MODE, MASK_DEV_RESET));

    // Il bit DEV_RESET torna a 0 al termine del reset (timeout 100 ms)
    uint8_t reg_val = 0U;

    for (uint32_t elapsed_ms = 0U; elapsed_ms < 100U; elapsed_ms++)
    {
        device->platform->delay_ms(1U);

        DRV2605L_ERROR_CHECK(read_register_8(device, REG_MODE, &reg_val));

        if (!(reg_val & MASK_DEV_RESET))
            return DRV2605L_ERR_OK;
    }

    return DRV2605L_ERR_TIMEOUT;
}

drv2605l_err_t drv2605l_get_status(const drv2605l_t *device, drv2605l_status_t *status)
{
    // Verifica i parametri
    if (!device || !status)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_STATUS, &reg_val));

    status->device_id   = (reg_val & MASK_DEVICE_ID) >> 5;
    status->diag_result = (reg_val & MASK_DIAG_RESULT) >> 3;
    status->over_temp   = (reg_val & MASK_OVER_TEMP) >> 1;
    status->oc_detect   = reg_val & MASK_OC_DETECT;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_standby(const drv2605l_t *device, uint8_t *standby)
{
    // Verifica i parametri
    if (!device || !standby)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_MODE, &reg_val));

    *standby = (reg_val & MASK_STANDBY) >> 6;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_standby(const drv2605l_t *device, const uint8_t standby)
{
    // Verifica i parametri
    if (!device || standby > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = standby << 6;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_MODE, MASK_STANDBY, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_mode(const drv2605l_t *device, drv2605l_mode_t *mode)
{
    // Verifica i parametri
    if (!device || !mode)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_MODE, &reg_val));

    *mode = (drv2605l_mode_t)(reg_val & MASK_MODE);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_mode(const drv2605l_t *device, const drv2605l_mode_t mode)
{
    // Verifica i parametri
    if (!device || mode > 7U)
        return DRV2605L_ERR_INVALID_ARG;

    // Con il trigger esterno la riproduzione parte dal pin IN/TRIG: verifica la libreria
    if (mode == DRV2605L_MODE_EXTERNAL_TRIGGER_EDGE || mode == DRV2605L_MODE_EXTERNAL_TRIGGER_LEVEL)
        DRV2605L_ERROR_CHECK(check_library(device));

    DRV2605L_ERROR_CHECK(update_register_8(device, REG_MODE, MASK_MODE, mode));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_config(const drv2605l_t *device, drv2605l_config_t *config)
{
    // Verifica i parametri
    if (!device || !config)
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x16, 0x20]
    // 0x16 : Registro Rated Voltage data[0]
    // 0x17 : Registro Overdrive Clamp data[1]
    // 0x18 : Registro Auto-Calibration Compensation Result data[2] (non usato)
    // 0x19 : Registro Auto-Calibration Back-EMF Result data[3] (non usato)
    // 0x1A : Registro Feedback Control data[4]
    // 0x1B : Registro Control 1 data[5]
    // 0x1C : Registro Control 2 data[6]
    // 0x1D : Registro Control 3 data[7]
    // 0x1E : Registro Control 4 data[8]
    // 0x1F : Registro Control 5 data[9]
    // 0x20 : Registro LRA Open Loop Period data[10]
    uint8_t data[11] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_RATED_VOLTAGE, sizeof(data), data));

    config->rated_voltage       = data[0];
    config->overdrive_clamp     = data[1];
    config->actuator            = (drv2605l_actuator_t)((data[4] & MASK_N_ERM_LRA) >> 7);
    config->brake_factor        = (drv2605l_brake_factor_t)((data[4] & MASK_FB_BRAKE_FACTOR) >> 4);
    config->loop_gain           = (drv2605l_loop_gain_t)((data[4] & MASK_LOOP_GAIN) >> 2);
    config->startup_boost       = (data[5] & MASK_STARTUP_BOOST) >> 7;
    config->ac_couple           = (data[5] & MASK_AC_COUPLE) >> 5;
    config->drive_time          = data[5] & MASK_DRIVE_TIME;
    config->bidir_input         = (data[6] & MASK_BIDIR_INPUT) >> 7;
    config->brake_stabilizer    = (data[6] & MASK_BRAKE_STABILIZER) >> 6;
    config->sample_time         = (drv2605l_sample_time_t)((data[6] & MASK_SAMPLE_TIME) >> 4);
    config->noise_gate          = (drv2605l_noise_gate_t)((data[7] & MASK_NG_THRESH) >> 6);
    config->erm_open_loop       = (data[7] & MASK_ERM_OPEN_LOOP) >> 5;
    config->supply_compensation = !(data[7] & MASK_SUPPLY_COMP_DIS);
    config->rtp_format          = (data[7] & MASK_DATA_FORMAT_RTP) >> 3;
    config->lra_drive_mode      = (data[7] & MASK_LRA_DRIVE_MODE) >> 2;
    config->analog_input        = (data[7] & MASK_N_PWM_ANALOG) >> 1;
    config->lra_open_loop       = data[7] & MASK_LRA_OPEN_LOOP;
    config->zero_crossing       = (drv2605l_zero_crossing_t)((data[8] & MASK_ZC_DET_TIME) >> 6);
    config->calibration_time = (drv2605l_calibration_time_t)((data[8] & MASK_AUTO_CAL_TIME) >> 4);
    config->auto_open_loop_count =
        (drv2605l_auto_open_loop_count_t)((data[9] & MASK_AUTO_OL_CNT) >> 6);
    config->lra_auto_open_loop = (data[9] & MASK_LRA_AUTO_OPEN_LOOP) >> 5;
    config->playback_interval =
        (drv2605l_playback_interval_t)((data[9] & MASK_PLAYBACK_INTERVAL) >> 4);
    config->lra_open_loop_period = data[10] & MASK_OL_LRA_PERIOD;

    // I bit [0-1] di blanking e dissipazione sono in Control 2
    uint8_t blanking_time = (data[6] & MASK_BLANKING_TIME_LOW) >> 2;
    uint8_t idiss_time    = data[6] & MASK_IDISS_TIME_LOW;

    // Solo per gli LRA, i bit [2-3] sono in Control 5
    if (config->actuator == DRV2605L_ACTUATOR_LRA)
    {
        blanking_time |= data[9] & MASK_BLANKING_TIME_HIGH;
        idiss_time |= (data[9] & MASK_IDISS_TIME_HIGH) << 2;
    }

    config->blanking_time = (drv2605l_blanking_time_t)blanking_time;
    config->idiss_time    = (drv2605l_idiss_time_t)idiss_time;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_config(const drv2605l_t *device, const drv2605l_config_t *config)
{
    // Verifica i parametri
    if (!device || !config)
        return DRV2605L_ERR_INVALID_ARG;

    // Verifica i campi a 1 bit
    if (config->actuator > 1U || config->startup_boost > 1U || config->ac_couple > 1U ||
        config->bidir_input > 1U || config->brake_stabilizer > 1U || config->erm_open_loop > 1U ||
        config->supply_compensation > 1U || config->rtp_format > 1U ||
        config->lra_drive_mode > 1U || config->analog_input > 1U || config->lra_open_loop > 1U ||
        config->lra_auto_open_loop > 1U || config->playback_interval > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    // Verifica i campi a 2 bit
    if (config->loop_gain > 3U || config->sample_time > 3U || config->noise_gate > 3U ||
        config->zero_crossing > 3U || config->calibration_time > 3U ||
        config->auto_open_loop_count > 3U)
        return DRV2605L_ERR_INVALID_ARG;

    // Verifica i campi con più bit (blanking e dissipazione: 4 valori per ERM, 16 per LRA)
    const uint8_t time_max = (config->actuator == DRV2605L_ACTUATOR_LRA) ? 15U : 3U;

    if (config->brake_factor > 7U || config->drive_time > 31U || config->blanking_time > time_max ||
        config->idiss_time > time_max || config->lra_open_loop_period > 127U)
        return DRV2605L_ERR_INVALID_ARG;

    // Scrive i registri [0x16, 0x20]
    // 0x16 : Registro Rated Voltage data[0]
    // 0x17 : Registro Overdrive Clamp data[1]
    // 0x18 : Registro Auto-Calibration Compensation Result data[2] (invariato)
    // 0x19 : Registro Auto-Calibration Back-EMF Result data[3] (invariato)
    // 0x1A : Registro Feedback Control data[4]
    // 0x1B : Registro Control 1 data[5]
    // 0x1C : Registro Control 2 data[6]
    // 0x1D : Registro Control 3 data[7]
    // 0x1E : Registro Control 4 data[8]
    // 0x1F : Registro Control 5 data[9]
    // 0x20 : Registro LRA Open Loop Period data[10]
    uint8_t data[11] = {0U};

    // Legge la calibrazione per riscriverla invariata: data[2], data[3] e il guadagno del
    // back-EMF in data[4]
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_CAL_COMP, 3U, &data[2]));
    data[4] &= MASK_BEMF_GAIN;

    data[0] = config->rated_voltage;
    data[1] = config->overdrive_clamp;
    data[4] |= config->actuator << 7;
    data[4] |= config->brake_factor << 4;
    data[4] |= config->loop_gain << 2;
    data[5] |= config->startup_boost << 7;
    data[5] |= config->ac_couple << 5;
    data[5] |= config->drive_time;
    data[6] |= config->bidir_input << 7;
    data[6] |= config->brake_stabilizer << 6;
    data[6] |= config->sample_time << 4;
    data[6] |= (config->blanking_time & 0x03U) << 2;
    data[6] |= config->idiss_time & 0x03U;
    data[7] |= config->noise_gate << 6;
    data[7] |= config->erm_open_loop << 5;
    data[7] |= !config->supply_compensation << 4;
    data[7] |= config->rtp_format << 3;
    data[7] |= config->lra_drive_mode << 2;
    data[7] |= config->analog_input << 1;
    data[7] |= config->lra_open_loop;
    data[8] |= config->zero_crossing << 6;
    data[8] |= config->calibration_time << 4;
    data[9] |= config->auto_open_loop_count << 6;
    data[9] |= config->lra_auto_open_loop << 5;
    data[9] |= config->playback_interval << 4;
    data[9] |= config->blanking_time & 0x0CU;
    data[9] |= config->idiss_time >> 2;
    data[10] = config->lra_open_loop_period;

    DRV2605L_ERROR_CHECK(write_register_burst(device, REG_RATED_VOLTAGE, sizeof(data), data));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_play_sequence(const drv2605l_t *device)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    // La riproduzione richiede il dispositivo attivo e la modalità trigger interno
    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_MODE, &reg_val));

    if ((reg_val & MASK_STANDBY) || (reg_val & MASK_MODE) != DRV2605L_MODE_INTERNAL_TRIGGER)
        return DRV2605L_ERR_INVALID_STATE;

    DRV2605L_ERROR_CHECK(check_library(device));

    // Avvia la riproduzione
    DRV2605L_ERROR_CHECK(write_register_8(device, REG_GO, MASK_GO));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_stop(const drv2605l_t *device)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    // Azzerare il bit GO interrompe la riproduzione
    DRV2605L_ERROR_CHECK(write_register_8(device, REG_GO, 0U));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_is_playing(const drv2605l_t *device, uint8_t *playing)
{
    // Verifica i parametri
    if (!device || !playing)
        return DRV2605L_ERR_INVALID_ARG;

    // Il bit GO resta a 1 per tutta la durata della riproduzione
    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_GO, &reg_val));

    *playing = reg_val & MASK_GO;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_wait_playback(const drv2605l_t *device, const uint32_t timeout_ms)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(wait_go(device, timeout_ms));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_play_effect(const drv2605l_t *device, const drv2605l_effect_t effect)
{
    // Verifica i parametri
    if (!device || effect == 0U || effect > 123U)
        return DRV2605L_ERR_INVALID_ARG;

    // Scrive i registri [0x04, 0x05]
    // 0x04 : Registro Waveform Sequencer 1 data[0] (effetto)
    // 0x05 : Registro Waveform Sequencer 2 data[1] (terminatore)
    const uint8_t data[2] = {effect, 0U};
    DRV2605L_ERROR_CHECK(write_register_burst(device, REG_WAVEFORM_SEQUENCER, sizeof(data), data));

    DRV2605L_ERROR_CHECK(drv2605l_play_sequence(device));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_library(const drv2605l_t *device, drv2605l_library_t *library)
{
    // Verifica i parametri
    if (!device || !library)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_LIBRARY_SEL, &reg_val));

    *library = (drv2605l_library_t)(reg_val & MASK_LIBRARY_SEL);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_library(const drv2605l_t *device, const drv2605l_library_t library)
{
    // Verifica i parametri
    if (!device || library > 7U)
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(update_register_8(device, REG_LIBRARY_SEL, MASK_LIBRARY_SEL, library));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_hi_z(const drv2605l_t *device, uint8_t *hi_z)
{
    // Verifica i parametri
    if (!device || !hi_z)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_LIBRARY_SEL, &reg_val));

    *hi_z = (reg_val & MASK_HI_Z) >> 4;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_hi_z(const drv2605l_t *device, const uint8_t hi_z)
{
    // Verifica i parametri
    if (!device || hi_z > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = hi_z << 4;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_LIBRARY_SEL, MASK_HI_Z, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_waveform(
    const drv2605l_t *device,
    const drv2605l_slot_t slot,
    drv2605l_effect_t *effect,
    uint16_t *delay_ms
)
{
    // Verifica i parametri
    if (!device || slot > 7U || !effect || !delay_ms)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_WAVEFORM_SEQUENCER + slot, &reg_val));

    // Con il bit WAIT a 1 lo slot contiene una pausa in multipli di 10 ms
    if (reg_val & MASK_WAIT)
    {
        *effect   = DRV2605L_EFFECT_STOP;
        *delay_ms = (reg_val & MASK_WAVEFORM) * 10U;
    } else
    {
        *effect   = (drv2605l_effect_t)(reg_val & MASK_WAVEFORM);
        *delay_ms = 0U;
    }

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_waveform_effect(
    const drv2605l_t *device,
    const drv2605l_slot_t slot,
    const drv2605l_effect_t effect
)
{
    // Verifica i parametri
    if (!device || slot > 7U || effect > 123U)
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(write_register_8(device, REG_WAVEFORM_SEQUENCER + slot, effect));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_waveform_delay(
    const drv2605l_t *device,
    const drv2605l_slot_t slot,
    const uint16_t delay_ms
)
{
    // Verifica i parametri
    if (!device || slot > 7U || delay_ms < 10U || delay_ms > 1270U || (delay_ms % 10U) != 0U)
        return DRV2605L_ERR_INVALID_ARG;

    // Il bit WAIT indica la pausa, i bit [0-6] la durata in multipli di 10 ms
    const uint8_t reg_val = MASK_WAIT | (delay_ms / 10U);
    DRV2605L_ERROR_CHECK(write_register_8(device, REG_WAVEFORM_SEQUENCER + slot, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_sequence(
    const drv2605l_t *device,
    drv2605l_sequence_item_t sequence[DRV2605L_SEQUENCE_LENGTH]
)
{
    // Verifica i parametri
    if (!device || !sequence)
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x04, 0x0B]
    // 0x04 : Registro Waveform Sequencer 1 data[0]
    // 0x05 : Registro Waveform Sequencer 2 data[1]
    // 0x06 : Registro Waveform Sequencer 3 data[2]
    // 0x07 : Registro Waveform Sequencer 4 data[3]
    // 0x08 : Registro Waveform Sequencer 5 data[4]
    // 0x09 : Registro Waveform Sequencer 6 data[5]
    // 0x0A : Registro Waveform Sequencer 7 data[6]
    // 0x0B : Registro Waveform Sequencer 8 data[7]
    uint8_t data[DRV2605L_SEQUENCE_LENGTH] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_WAVEFORM_SEQUENCER, sizeof(data), data));

    // Gli slot dopo il terminatore possono contenere valori residui: vengono restituiti a 0
    uint8_t ended = 0U;

    for (uint8_t i = 0U; i < DRV2605L_SEQUENCE_LENGTH; i++)
    {
        const uint8_t value = data[i] & MASK_WAVEFORM;

        sequence[i].effect   = DRV2605L_EFFECT_STOP;
        sequence[i].delay_ms = 0U;

        if (!(data[i] & MASK_WAIT) && value == 0U)
            ended = 1U;

        if (ended)
            continue;

        // Con il bit WAIT a 1 lo slot contiene una pausa in multipli di 10 ms
        if (data[i] & MASK_WAIT)
            sequence[i].delay_ms = value * 10U;
        else
            sequence[i].effect = (drv2605l_effect_t)value;
    }

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_sequence(
    const drv2605l_t *device,
    const drv2605l_sequence_item_t *sequence,
    const uint8_t length
)
{
    // Verifica i parametri
    if (!device || !sequence || length == 0U || length > DRV2605L_SEQUENCE_LENGTH)
        return DRV2605L_ERR_INVALID_ARG;

    // Scrive i registri [0x04, 0x0B]
    // 0x04 : Registro Waveform Sequencer 1 data[0]
    // 0x05 : Registro Waveform Sequencer 2 data[1]
    // 0x06 : Registro Waveform Sequencer 3 data[2]
    // 0x07 : Registro Waveform Sequencer 4 data[3]
    // 0x08 : Registro Waveform Sequencer 5 data[4]
    // 0x09 : Registro Waveform Sequencer 6 data[5]
    // 0x0A : Registro Waveform Sequencer 7 data[6]
    // 0x0B : Registro Waveform Sequencer 8 data[7]
    uint8_t data[DRV2605L_SEQUENCE_LENGTH] = {0U};

    for (uint8_t i = 0U; i < length; i++)
    {
        const drv2605l_effect_t effect = sequence[i].effect;
        const uint16_t delay_ms        = sequence[i].delay_ms;

        // Ogni elemento contiene un effetto oppure una pausa, non entrambi
        if ((effect == 0U) == (delay_ms == 0U))
            return DRV2605L_ERR_INVALID_ARG;

        if (effect > 123U || delay_ms > 1270U || (delay_ms % 10U) != 0U)
            return DRV2605L_ERR_INVALID_ARG;

        // Il bit WAIT indica la pausa, i bit [0-6] la durata in multipli di 10 ms
        data[i] = delay_ms ? (MASK_WAIT | (delay_ms / 10U)) : effect;
    }

    // Con meno di 8 elementi scrive anche il terminatore (già a 0) nello slot successivo
    const uint8_t count = (length < DRV2605L_SEQUENCE_LENGTH) ? length + 1U : length;
    DRV2605L_ERROR_CHECK(write_register_burst(device, REG_WAVEFORM_SEQUENCER, count, data));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_rtp(const drv2605l_t *device, int16_t *value)
{
    // Verifica i parametri
    if (!device || !value)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t control_3 = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_3, &control_3));

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_RTP_INPUT, &reg_val));

    // Nel formato signed il valore è un intero con segno a 8 bit
    *value = (control_3 & MASK_DATA_FORMAT_RTP) ? (int16_t)reg_val : (int16_t)(int8_t)reg_val;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_rtp(const drv2605l_t *device, const int16_t value)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_3, &reg_val));

    // Il valore ammesso dipende dal formato (unsigned: [0, 255], signed: [-127, 127])
    const int16_t min = (reg_val & MASK_DATA_FORMAT_RTP) ? 0 : -127;
    const int16_t max = (reg_val & MASK_DATA_FORMAT_RTP) ? 255 : 127;

    if (value < min || value > max)
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(write_register_8(device, REG_RTP_INPUT, (uint8_t)value));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_overdrive_offset(const drv2605l_t *device, int16_t *offset_ms)
{
    return get_offset(device, REG_OVERDRIVE_OFFSET, offset_ms);
}

drv2605l_err_t drv2605l_set_overdrive_offset(const drv2605l_t *device, const int16_t offset_ms)
{
    return set_offset(device, REG_OVERDRIVE_OFFSET, offset_ms);
}

drv2605l_err_t drv2605l_get_sustain_positive_offset(const drv2605l_t *device, int16_t *offset_ms)
{
    return get_offset(device, REG_SUSTAIN_POS_OFFSET, offset_ms);
}

drv2605l_err_t drv2605l_set_sustain_positive_offset(
    const drv2605l_t *device,
    const int16_t offset_ms
)
{
    return set_offset(device, REG_SUSTAIN_POS_OFFSET, offset_ms);
}

drv2605l_err_t drv2605l_get_sustain_negative_offset(const drv2605l_t *device, int16_t *offset_ms)
{
    return get_offset(device, REG_SUSTAIN_NEG_OFFSET, offset_ms);
}

drv2605l_err_t drv2605l_set_sustain_negative_offset(
    const drv2605l_t *device,
    const int16_t offset_ms
)
{
    return set_offset(device, REG_SUSTAIN_NEG_OFFSET, offset_ms);
}

drv2605l_err_t drv2605l_get_brake_offset(const drv2605l_t *device, int16_t *offset_ms)
{
    return get_offset(device, REG_BRAKE_OFFSET, offset_ms);
}

drv2605l_err_t drv2605l_set_brake_offset(const drv2605l_t *device, const int16_t offset_ms)
{
    return set_offset(device, REG_BRAKE_OFFSET, offset_ms);
}

drv2605l_err_t drv2605l_setup_audio_to_vibe(const drv2605l_t *device)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(drv2605l_set_ac_couple(device, 1U));

    DRV2605L_ERROR_CHECK(drv2605l_set_analog_input(device, 1U));

    DRV2605L_ERROR_CHECK(drv2605l_set_mode(device, DRV2605L_MODE_AUDIO_TO_VIBE));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_audio_peak_time(
    const drv2605l_t *device,
    drv2605l_audio_peak_time_t *peak_time
)
{
    // Verifica i parametri
    if (!device || !peak_time)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_ATH_CONTROL, &reg_val));

    *peak_time = (drv2605l_audio_peak_time_t)((reg_val & MASK_ATH_PEAK_TIME) >> 2);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_audio_peak_time(
    const drv2605l_t *device,
    const drv2605l_audio_peak_time_t peak_time
)
{
    // Verifica i parametri
    if (!device || peak_time > 3U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = peak_time << 2;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_ATH_CONTROL, MASK_ATH_PEAK_TIME, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_audio_filter(const drv2605l_t *device, drv2605l_audio_filter_t *filter)
{
    // Verifica i parametri
    if (!device || !filter)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_ATH_CONTROL, &reg_val));

    *filter = (drv2605l_audio_filter_t)(reg_val & MASK_ATH_FILTER);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_audio_filter(
    const drv2605l_t *device,
    const drv2605l_audio_filter_t filter
)
{
    // Verifica i parametri
    if (!device || filter > 3U)
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(update_register_8(device, REG_ATH_CONTROL, MASK_ATH_FILTER, filter));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_audio_min_input(const drv2605l_t *device, float *voltage_v)
{
    // Verifica i parametri
    if (!device || !voltage_v)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_ATH_MIN_INPUT, &reg_val));

    // Il codice 255 corrisponde a 1.8 V picco-picco
    *voltage_v = (float)reg_val * 1.8f / 255.0f;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_audio_min_input(const drv2605l_t *device, const float voltage_v)
{
    // Verifica i parametri (il confronto scarta anche i valori non numerici)
    if (!device || !(voltage_v >= 0.0f && voltage_v <= 1.8f))
        return DRV2605L_ERR_INVALID_ARG;

    // Il codice 255 corrisponde a 1.8 V picco-picco
    const uint8_t reg_val = (uint8_t)roundf(voltage_v * 255.0f / 1.8f);
    DRV2605L_ERROR_CHECK(write_register_8(device, REG_ATH_MIN_INPUT, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_audio_max_input(const drv2605l_t *device, float *voltage_v)
{
    // Verifica i parametri
    if (!device || !voltage_v)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_ATH_MAX_INPUT, &reg_val));

    // Il codice 255 corrisponde a 1.8 V picco-picco
    *voltage_v = (float)reg_val * 1.8f / 255.0f;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_audio_max_input(const drv2605l_t *device, const float voltage_v)
{
    // Verifica i parametri (il confronto scarta anche i valori non numerici)
    if (!device || !(voltage_v >= 0.0f && voltage_v <= 1.8f))
        return DRV2605L_ERR_INVALID_ARG;

    // Il codice 255 corrisponde a 1.8 V picco-picco
    const uint8_t reg_val = (uint8_t)roundf(voltage_v * 255.0f / 1.8f);
    DRV2605L_ERROR_CHECK(write_register_8(device, REG_ATH_MAX_INPUT, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_audio_min_drive(const drv2605l_t *device, float *drive_percent)
{
    // Verifica i parametri
    if (!device || !drive_percent)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_ATH_MIN_DRIVE, &reg_val));

    // Il codice 255 corrisponde al 100 %
    *drive_percent = (float)reg_val * 100.0f / 255.0f;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_audio_min_drive(const drv2605l_t *device, const float drive_percent)
{
    // Verifica i parametri (il confronto scarta anche i valori non numerici)
    if (!device || !(drive_percent >= 0.0f && drive_percent <= 100.0f))
        return DRV2605L_ERR_INVALID_ARG;

    // Il codice 255 corrisponde al 100 %
    const uint8_t reg_val = (uint8_t)roundf(drive_percent * 255.0f / 100.0f);
    DRV2605L_ERROR_CHECK(write_register_8(device, REG_ATH_MIN_DRIVE, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_audio_max_drive(const drv2605l_t *device, float *drive_percent)
{
    // Verifica i parametri
    if (!device || !drive_percent)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_ATH_MAX_DRIVE, &reg_val));

    // Il codice 255 corrisponde al 100 %
    *drive_percent = (float)reg_val * 100.0f / 255.0f;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_audio_max_drive(const drv2605l_t *device, const float drive_percent)
{
    // Verifica i parametri
    if (!device || !(drive_percent >= 0.0f && drive_percent <= 100.0f))
        return DRV2605L_ERR_INVALID_ARG;

    // Il codice 255 corrisponde al 100 %
    const uint8_t reg_val = (uint8_t)roundf(drive_percent * 255.0f / 100.0f);
    DRV2605L_ERROR_CHECK(write_register_8(device, REG_ATH_MAX_DRIVE, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_erm_rated_voltage(const drv2605l_t *device, float *voltage_v)
{
    // Verifica i parametri
    if (!device || !voltage_v)
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x16, 0x1A]
    // 0x16 : Registro Rated Voltage data[0]
    // 0x17 : Registro Overdrive Clamp data[1] (non usato)
    // 0x18 : Registro Auto-Calibration Compensation Result data[2] (non usato)
    // 0x19 : Registro Auto-Calibration Back-EMF Result data[3] (non usato)
    // 0x1A : Registro Feedback Control data[4]
    uint8_t data[5] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_RATED_VOLTAGE, sizeof(data), data));

    if (data[4] & MASK_N_ERM_LRA)
        return DRV2605L_ERR_INVALID_STATE;

    // Ogni unità del codice vale 21.18 mV
    *voltage_v = (float)data[0] * 0.02118f;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_erm_rated_voltage(const drv2605l_t *device, const float voltage_v)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    const float code = roundf(voltage_v / 0.02118f);

    if (!(code >= 0.0f && code <= 255.0f))
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t feedback = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_FEEDBACK, &feedback));

    if (feedback & MASK_N_ERM_LRA)
        return DRV2605L_ERR_INVALID_STATE;

    DRV2605L_ERROR_CHECK(write_register_8(device, REG_RATED_VOLTAGE, (uint8_t)code));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_lra_rated_voltage(
    const drv2605l_t *device,
    const float frequency_hz,
    float *voltage_v
)
{
    // Verifica i parametri
    if (!device || !voltage_v || !(frequency_hz >= 125.0f && frequency_hz <= 300.0f))
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x16, 0x1C]
    // 0x16 : Registro Rated Voltage data[0]
    // 0x17 : Registro Overdrive Clamp data[1] (non usato)
    // 0x18 : Registro Auto-Calibration Compensation Result data[2] (non usato)
    // 0x19 : Registro Auto-Calibration Back-EMF Result data[3] (non usato)
    // 0x1A : Registro Feedback Control data[4]
    // 0x1B : Registro Control 1 data[5] (non usato)
    // 0x1C : Registro Control 2 data[6]
    uint8_t data[7] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_RATED_VOLTAGE, sizeof(data), data));

    if (!(data[4] & MASK_N_ERM_LRA))
        return DRV2605L_ERR_INVALID_STATE;

    // Tempo di campionamento in us per ogni codice di SAMPLE_TIME
    static const float sample_time_us[] = {150.0f, 200.0f, 250.0f, 300.0f};

    const float sample_us = sample_time_us[(data[6] & MASK_SAMPLE_TIME) >> 4];
    const float factor    = sqrtf(1.0f - (4.0f * sample_us + 300.0f) * frequency_hz / 1e6f);

    *voltage_v = (float)data[0] * 0.02058f / factor;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_lra_rated_voltage(
    const drv2605l_t *device,
    const float voltage_v,
    const float frequency_hz
)
{
    // Verifica i parametri
    if (!device || !(frequency_hz >= 125.0f && frequency_hz <= 300.0f))
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x1A, 0x1C]
    // 0x1A : Registro Feedback Control data[0]
    // 0x1B : Registro Control 1 data[1] (non usato)
    // 0x1C : Registro Control 2 data[2]
    uint8_t data[3] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_FEEDBACK, sizeof(data), data));

    if (!(data[0] & MASK_N_ERM_LRA))
        return DRV2605L_ERR_INVALID_STATE;

    // Tempo di campionamento in us per ogni codice di SAMPLE_TIME
    static const float sample_time_us[] = {150.0f, 200.0f, 250.0f, 300.0f};

    const float sample_us = sample_time_us[(data[2] & MASK_SAMPLE_TIME) >> 4];
    const float factor    = sqrtf(1.0f - (4.0f * sample_us + 300.0f) * frequency_hz / 1e6f);

    const float code = roundf(voltage_v * factor / 0.02058f);

    if (!(code >= 0.0f && code <= 255.0f))
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(write_register_8(device, REG_RATED_VOLTAGE, (uint8_t)code));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_erm_open_loop_voltage(const drv2605l_t *device, float *voltage_v)
{
    // Verifica i parametri
    if (!device || !voltage_v)
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x17, 0x1A]
    // 0x17 : Registro Overdrive Clamp data[0]
    // 0x18 : Registro Auto-Calibration Compensation Result data[1] (non usato)
    // 0x19 : Registro Auto-Calibration Back-EMF Result data[2] (non usato)
    // 0x1A : Registro Feedback Control data[3]
    uint8_t data[4] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_OD_CLAMP, sizeof(data), data));

    if (data[3] & MASK_N_ERM_LRA)
        return DRV2605L_ERR_INVALID_STATE;

    *voltage_v = (float)data[0] * 0.02159f;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_erm_open_loop_voltage(const drv2605l_t *device, const float voltage_v)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    const float code = roundf(voltage_v / 0.02159f);

    if (!(code >= 0.0f && code <= 255.0f))
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_FEEDBACK, &reg_val));

    if (reg_val & MASK_N_ERM_LRA)
        return DRV2605L_ERR_INVALID_STATE;

    DRV2605L_ERROR_CHECK(write_register_8(device, REG_OD_CLAMP, (uint8_t)code));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_lra_open_loop_voltage(
    const drv2605l_t *device,
    const float frequency_hz,
    float *voltage_v
)
{
    // Verifica i parametri
    if (!device || !voltage_v || !(frequency_hz >= 125.0f && frequency_hz <= 300.0f))
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x17, 0x1A]
    // 0x17 : Registro Overdrive Clamp data[0]
    // 0x18 : Registro Auto-Calibration Compensation Result data[1] (non usato)
    // 0x19 : Registro Auto-Calibration Back-EMF Result data[2] (non usato)
    // 0x1A : Registro Feedback Control data[3]
    uint8_t data[4] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_OD_CLAMP, sizeof(data), data));

    if (!(data[3] & MASK_N_ERM_LRA))
        return DRV2605L_ERR_INVALID_STATE;

    *voltage_v = (float)data[0] * 0.02132f * sqrtf(1.0f - 800.0f * frequency_hz / 1e6f);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_lra_open_loop_voltage(
    const drv2605l_t *device,
    const float voltage_v,
    const float frequency_hz
)
{
    // Verifica i parametri
    if (!device || !(frequency_hz >= 125.0f && frequency_hz <= 300.0f))
        return DRV2605L_ERR_INVALID_ARG;

    const float step_v = 0.02132f * sqrtf(1.0f - 800.0f * frequency_hz / 1e6f);
    const float code   = roundf(voltage_v / step_v);

    if (!(code >= 0.0f && code <= 255.0f))
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_FEEDBACK, &reg_val));

    if (!(reg_val & MASK_N_ERM_LRA))
        return DRV2605L_ERR_INVALID_STATE;

    DRV2605L_ERROR_CHECK(write_register_8(device, REG_OD_CLAMP, (uint8_t)code));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_erm_clamp_voltage(const drv2605l_t *device, float *voltage_v)
{
    // Verifica i parametri
    if (!device || !voltage_v)
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x17, 0x1C]
    // 0x17 : Registro Overdrive Clamp data[0]
    // 0x18 : Registro Auto-Calibration Compensation Result data[1] (non usato)
    // 0x19 : Registro Auto-Calibration Back-EMF Result data[2] (non usato)
    // 0x1A : Registro Feedback Control data[3]
    // 0x1B : Registro Control 1 data[4]
    // 0x1C : Registro Control 2 data[5]
    uint8_t data[6] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_OD_CLAMP, sizeof(data), data));

    if (data[3] & MASK_N_ERM_LRA)
        return DRV2605L_ERR_INVALID_STATE;

    // Tempi di blanking e di dissipazione ERM in us per ogni codice
    static const float time_us[] = {45.0f, 75.0f, 150.0f, 225.0f};

    const float drive_us    = 1000.0f + 200.0f * (float)(data[4] & MASK_DRIVE_TIME);
    const float blanking_us = time_us[(data[5] & MASK_BLANKING_TIME_LOW) >> 2];
    const float idiss_us    = time_us[data[5] & MASK_IDISS_TIME_LOW];
    const float factor      = (drive_us - 300.0f) / (drive_us + idiss_us + blanking_us);

    // Ogni unità del codice vale 21.64 mV, ridotti in base ai tempi del ciclo di pilotaggio
    *voltage_v = (float)data[0] * 0.02164f * factor;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_erm_clamp_voltage(const drv2605l_t *device, const float voltage_v)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x1A, 0x1C]
    // 0x1A : Registro Feedback Control data[0]
    // 0x1B : Registro Control 1 data[1]
    // 0x1C : Registro Control 2 data[2]
    uint8_t data[3] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_FEEDBACK, sizeof(data), data));

    if (data[0] & MASK_N_ERM_LRA)
        return DRV2605L_ERR_INVALID_STATE;

    // Tempi di blanking e di dissipazione ERM in us per ogni codice
    static const float time_us[] = {45.0f, 75.0f, 150.0f, 225.0f};

    const float drive_us    = 1000.0f + 200.0f * (float)(data[1] & MASK_DRIVE_TIME);
    const float blanking_us = time_us[(data[2] & MASK_BLANKING_TIME_LOW) >> 2];
    const float idiss_us    = time_us[data[2] & MASK_IDISS_TIME_LOW];
    const float factor      = (drive_us - 300.0f) / (drive_us + idiss_us + blanking_us);

    const float code = roundf(voltage_v / (0.02164f * factor));

    if (!(code >= 0.0f && code <= 255.0f))
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(write_register_8(device, REG_OD_CLAMP, (uint8_t)code));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_lra_clamp_voltage(const drv2605l_t *device, float *voltage_v)
{
    // Verifica i parametri
    if (!device || !voltage_v)
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x17, 0x1A]
    // 0x17 : Registro Overdrive Clamp data[0]
    // 0x18 : Registro Auto-Calibration Compensation Result data[1] (non usato)
    // 0x19 : Registro Auto-Calibration Back-EMF Result data[2] (non usato)
    // 0x1A : Registro Feedback Control data[3]
    uint8_t data[4] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_OD_CLAMP, sizeof(data), data));

    if (!(data[3] & MASK_N_ERM_LRA))
        return DRV2605L_ERR_INVALID_STATE;

    *voltage_v = (float)data[0] * 0.02122f;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_lra_clamp_voltage(const drv2605l_t *device, const float voltage_v)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    const float code = roundf(voltage_v / 0.02122f);

    if (!(code >= 0.0f && code <= 255.0f))
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_FEEDBACK, &reg_val));

    if (!(reg_val & MASK_N_ERM_LRA))
        return DRV2605L_ERR_INVALID_STATE;

    DRV2605L_ERROR_CHECK(write_register_8(device, REG_OD_CLAMP, (uint8_t)code));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_actuator(const drv2605l_t *device, drv2605l_actuator_t *actuator)
{
    // Verifica i parametri
    if (!device || !actuator)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_FEEDBACK, &reg_val));

    *actuator = (drv2605l_actuator_t)((reg_val & MASK_N_ERM_LRA) >> 7);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_actuator(const drv2605l_t *device, const drv2605l_actuator_t actuator)
{
    // Verifica i parametri
    if (!device || actuator > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = actuator << 7;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_FEEDBACK, MASK_N_ERM_LRA, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_brake_factor(
    const drv2605l_t *device,
    drv2605l_brake_factor_t *brake_factor
)
{
    // Verifica i parametri
    if (!device || !brake_factor)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_FEEDBACK, &reg_val));

    *brake_factor = (drv2605l_brake_factor_t)((reg_val & MASK_FB_BRAKE_FACTOR) >> 4);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_brake_factor(
    const drv2605l_t *device,
    const drv2605l_brake_factor_t brake_factor
)
{
    // Verifica i parametri
    if (!device || brake_factor > 7U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = brake_factor << 4;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_FEEDBACK, MASK_FB_BRAKE_FACTOR, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_loop_gain(const drv2605l_t *device, drv2605l_loop_gain_t *loop_gain)
{
    // Verifica i parametri
    if (!device || !loop_gain)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_FEEDBACK, &reg_val));

    *loop_gain = (drv2605l_loop_gain_t)((reg_val & MASK_LOOP_GAIN) >> 2);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_loop_gain(
    const drv2605l_t *device,
    const drv2605l_loop_gain_t loop_gain
)
{
    // Verifica i parametri
    if (!device || loop_gain > 3U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = loop_gain << 2;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_FEEDBACK, MASK_LOOP_GAIN, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_bemf_gain(const drv2605l_t *device, drv2605l_bemf_gain_t *bemf_gain)
{
    // Verifica i parametri
    if (!device || !bemf_gain)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_FEEDBACK, &reg_val));

    *bemf_gain = (drv2605l_bemf_gain_t)(reg_val & MASK_BEMF_GAIN);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_bemf_gain(
    const drv2605l_t *device,
    const drv2605l_bemf_gain_t bemf_gain
)
{
    // Verifica i parametri
    if (!device || bemf_gain > 3U)
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(update_register_8(device, REG_FEEDBACK, MASK_BEMF_GAIN, bemf_gain));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_startup_boost(const drv2605l_t *device, uint8_t *startup_boost)
{
    // Verifica i parametri
    if (!device || !startup_boost)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_1, &reg_val));

    *startup_boost = (reg_val & MASK_STARTUP_BOOST) >> 7;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_startup_boost(const drv2605l_t *device, const uint8_t startup_boost)
{
    // Verifica i parametri
    if (!device || startup_boost > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = startup_boost << 7;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_1, MASK_STARTUP_BOOST, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_ac_couple(const drv2605l_t *device, uint8_t *ac_couple)
{
    // Verifica i parametri
    if (!device || !ac_couple)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_1, &reg_val));

    *ac_couple = (reg_val & MASK_AC_COUPLE) >> 5;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_ac_couple(const drv2605l_t *device, const uint8_t ac_couple)
{
    // Verifica i parametri
    if (!device || ac_couple > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = ac_couple << 5;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_1, MASK_AC_COUPLE, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_drive_time(const drv2605l_t *device, uint16_t *drive_time_us)
{
    // Verifica i parametri
    if (!device || !drive_time_us)
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x1A, 0x1B]
    // 0x1A : Registro Feedback Control data[0]
    // 0x1B : Registro Control 1 data[1]
    uint8_t data[2] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_FEEDBACK, sizeof(data), data));

    const uint8_t code = data[1] & MASK_DRIVE_TIME;

    // LRA: 500 us + codice * 100 us, ERM: 1000 us + codice * 200 us
    if (data[0] & MASK_N_ERM_LRA)
        *drive_time_us = 500U + code * 100U;
    else
        *drive_time_us = 1000U + code * 200U;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_drive_time(const drv2605l_t *device, const uint16_t drive_time_us)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_FEEDBACK, &reg_val));

    // LRA: 500 us + codice * 100 us, ERM: 1000 us + codice * 200 us
    const uint16_t base_us = (reg_val & MASK_N_ERM_LRA) ? 500U : 1000U;
    const uint16_t step_us = (reg_val & MASK_N_ERM_LRA) ? 100U : 200U;

    if (drive_time_us < base_us || ((drive_time_us - base_us) % step_us) != 0U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint16_t code = (drive_time_us - base_us) / step_us;

    if (code > 31U)
        return DRV2605L_ERR_INVALID_ARG;

    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_1, MASK_DRIVE_TIME, code));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_drive_time_from_frequency(
    const drv2605l_t *device,
    const float frequency_hz
)
{
    // Verifica i parametri
    if (!device || !(frequency_hz >= 125.0f && frequency_hz <= 300.0f))
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_FEEDBACK, &reg_val));

    if (!(reg_val & MASK_N_ERM_LRA))
        return DRV2605L_ERR_INVALID_STATE;

    // Il drive time iniziale consigliato è metà del periodo
    const float drive_time_us = 500000.0f / frequency_hz;
    uint8_t code              = (uint8_t)roundf((drive_time_us - 500.0f) / 100.0f);

    // Sotto 139 Hz il drive time ideale supera il massimo e viene limitato
    if (code > 31U)
        code = 31U;

    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_1, MASK_DRIVE_TIME, code));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_bidir_input(const drv2605l_t *device, uint8_t *bidir_input)
{
    // Verifica i parametri
    if (!device || !bidir_input)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_2, &reg_val));

    *bidir_input = (reg_val & MASK_BIDIR_INPUT) >> 7;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_bidir_input(const drv2605l_t *device, const uint8_t bidir_input)
{
    // Verifica i parametri
    if (!device || bidir_input > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = bidir_input << 7;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_2, MASK_BIDIR_INPUT, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_brake_stabilizer(const drv2605l_t *device, uint8_t *brake_stabilizer)
{
    // Verifica i parametri
    if (!device || !brake_stabilizer)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_2, &reg_val));

    *brake_stabilizer = (reg_val & MASK_BRAKE_STABILIZER) >> 6;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_brake_stabilizer(
    const drv2605l_t *device,
    const uint8_t brake_stabilizer
)
{
    // Verifica i parametri
    if (!device || brake_stabilizer > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = brake_stabilizer << 6;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_2, MASK_BRAKE_STABILIZER, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_sample_time(
    const drv2605l_t *device,
    drv2605l_sample_time_t *sample_time
)
{
    // Verifica i parametri
    if (!device || !sample_time)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_2, &reg_val));

    *sample_time = (drv2605l_sample_time_t)((reg_val & MASK_SAMPLE_TIME) >> 4);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_sample_time(
    const drv2605l_t *device,
    const drv2605l_sample_time_t sample_time
)
{
    // Verifica i parametri
    if (!device || sample_time > 3U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = sample_time << 4;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_2, MASK_SAMPLE_TIME, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_blanking_time(
    const drv2605l_t *device,
    drv2605l_blanking_time_t *blanking_time
)
{
    // Verifica i parametri
    if (!device || !blanking_time)
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x1A, 0x1F]
    // 0x1A : Registro Feedback Control data[0]
    // 0x1B : Registro Control 1 data[1] (non usato)
    // 0x1C : Registro Control 2 data[2]
    // 0x1D : Registro Control 3 data[3] (non usato)
    // 0x1E : Registro Control 4 data[4] (non usato)
    // 0x1F : Registro Control 5 data[5]
    uint8_t data[6] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_FEEDBACK, sizeof(data), data));

    // I bit [0-1] sono nei bit [2-3] di Control 2
    uint8_t code = (data[2] & MASK_BLANKING_TIME_LOW) >> 2;

    // Solo per gli LRA, i bit [2-3] sono nei bit [2-3] di Control 5
    if (data[0] & MASK_N_ERM_LRA)
        code |= data[5] & MASK_BLANKING_TIME_HIGH;

    *blanking_time = (drv2605l_blanking_time_t)code;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_blanking_time(
    const drv2605l_t *device,
    const drv2605l_blanking_time_t blanking_time
)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_FEEDBACK, &reg_val));

    // Gli ERM ammettono 4 valori, gli LRA 16
    if (blanking_time > ((reg_val & MASK_N_ERM_LRA) ? 15U : 3U))
        return DRV2605L_ERR_INVALID_ARG;

    // I bit [0-1] vanno nei bit [2-3] di Control 2
    const uint8_t low = (blanking_time & 0x03U) << 2;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_2, MASK_BLANKING_TIME_LOW, low));

    // I bit [2-3] vanno nei bit [2-3] di Control 5
    const uint8_t high = blanking_time & 0x0CU;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_5, MASK_BLANKING_TIME_HIGH, high));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_idiss_time(const drv2605l_t *device, drv2605l_idiss_time_t *idiss_time)
{
    // Verifica i parametri
    if (!device || !idiss_time)
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x1A, 0x1F]
    // 0x1A : Registro Feedback Control data[0]
    // 0x1B : Registro Control 1 data[1] (non usato)
    // 0x1C : Registro Control 2 data[2]
    // 0x1D : Registro Control 3 data[3] (non usato)
    // 0x1E : Registro Control 4 data[4] (non usato)
    // 0x1F : Registro Control 5 data[5]
    uint8_t data[6] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_FEEDBACK, sizeof(data), data));

    // I bit [0-1] sono nei bit [0-1] di Control 2
    uint8_t code = data[2] & MASK_IDISS_TIME_LOW;

    // Solo per gli LRA, i bit [2-3] sono nei bit [0-1] di Control 5
    if (data[0] & MASK_N_ERM_LRA)
        code |= (data[5] & MASK_IDISS_TIME_HIGH) << 2;

    *idiss_time = (drv2605l_idiss_time_t)code;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_idiss_time(
    const drv2605l_t *device,
    const drv2605l_idiss_time_t idiss_time
)
{
    // Verifica il parametro
    if (!device)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_FEEDBACK, &reg_val));

    // Gli ERM ammettono 4 valori, gli LRA 16
    if (idiss_time > ((reg_val & MASK_N_ERM_LRA) ? 15U : 3U))
        return DRV2605L_ERR_INVALID_ARG;

    // I bit [0-1] vanno nei bit [0-1] di Contro l2
    const uint8_t low = idiss_time & 0x03U;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_2, MASK_IDISS_TIME_LOW, low));

    // I bit [2-3] vanno nei bit [0-1] di Control 5
    const uint8_t high = idiss_time >> 2;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_5, MASK_IDISS_TIME_HIGH, high));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_noise_gate(const drv2605l_t *device, drv2605l_noise_gate_t *noise_gate)
{
    // Verifica i parametri
    if (!device || !noise_gate)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_3, &reg_val));

    *noise_gate = (drv2605l_noise_gate_t)((reg_val & MASK_NG_THRESH) >> 6);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_noise_gate(
    const drv2605l_t *device,
    const drv2605l_noise_gate_t noise_gate
)
{
    // Verifica i parametri
    if (!device || noise_gate > 3U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = noise_gate << 6;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_3, MASK_NG_THRESH, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_erm_open_loop(const drv2605l_t *device, uint8_t *erm_open_loop)
{
    // Verifica i parametri
    if (!device || !erm_open_loop)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_3, &reg_val));

    *erm_open_loop = (reg_val & MASK_ERM_OPEN_LOOP) >> 5;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_erm_open_loop(const drv2605l_t *device, const uint8_t erm_open_loop)
{
    // Verifica i parametri
    if (!device || erm_open_loop > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = erm_open_loop << 5;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_3, MASK_ERM_OPEN_LOOP, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_supply_compensation(
    const drv2605l_t *device,
    uint8_t *supply_compensation
)
{
    // Verifica i parametri
    if (!device || !supply_compensation)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_3, &reg_val));

    // La compensazione è abilitata con SUPPLY_COMP_DIS a 0
    *supply_compensation = !(reg_val & MASK_SUPPLY_COMP_DIS);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_supply_compensation(
    const drv2605l_t *device,
    const uint8_t supply_compensation
)
{
    // Verifica i parametri
    if (!device || supply_compensation > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    // La compensazione è abilitata con SUPPLY_COMP_DIS a 0
    const uint8_t reg_val = !supply_compensation << 4;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_3, MASK_SUPPLY_COMP_DIS, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_rtp_format(const drv2605l_t *device, uint8_t *rtp_format)
{
    // Verifica i parametri
    if (!device || !rtp_format)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_3, &reg_val));

    *rtp_format = (reg_val & MASK_DATA_FORMAT_RTP) >> 3;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_rtp_format(const drv2605l_t *device, const uint8_t rtp_format)
{
    // Verifica i parametri
    if (!device || rtp_format > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = rtp_format << 3;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_3, MASK_DATA_FORMAT_RTP, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_lra_drive_mode(const drv2605l_t *device, uint8_t *lra_drive_mode)
{
    // Verifica i parametri
    if (!device || !lra_drive_mode)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_3, &reg_val));

    *lra_drive_mode = (reg_val & MASK_LRA_DRIVE_MODE) >> 2;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_lra_drive_mode(const drv2605l_t *device, const uint8_t lra_drive_mode)
{
    // Verifica i parametri
    if (!device || lra_drive_mode > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = lra_drive_mode << 2;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_3, MASK_LRA_DRIVE_MODE, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_analog_input(const drv2605l_t *device, uint8_t *analog_input)
{
    // Verifica i parametri
    if (!device || !analog_input)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_3, &reg_val));

    *analog_input = (reg_val & MASK_N_PWM_ANALOG) >> 1;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_analog_input(const drv2605l_t *device, const uint8_t analog_input)
{
    // Verifica i parametri
    if (!device || analog_input > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = analog_input << 1;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_3, MASK_N_PWM_ANALOG, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_lra_open_loop(const drv2605l_t *device, uint8_t *lra_open_loop)
{
    // Verifica i parametri
    if (!device || !lra_open_loop)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_3, &reg_val));

    *lra_open_loop = reg_val & MASK_LRA_OPEN_LOOP;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_lra_open_loop(const drv2605l_t *device, const uint8_t lra_open_loop)
{
    // Verifica i parametri
    if (!device || lra_open_loop > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = lra_open_loop;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_3, MASK_LRA_OPEN_LOOP, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_zero_crossing(
    const drv2605l_t *device,
    drv2605l_zero_crossing_t *zero_crossing
)
{
    // Verifica i parametri
    if (!device || !zero_crossing)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_4, &reg_val));

    *zero_crossing = (drv2605l_zero_crossing_t)((reg_val & MASK_ZC_DET_TIME) >> 6);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_zero_crossing(
    const drv2605l_t *device,
    const drv2605l_zero_crossing_t zero_crossing
)
{
    // Verifica i parametri
    if (!device || zero_crossing > 3U)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_4, &reg_val));

    // OTP_PROGRAM resta a 0 per non programmare la memoria OTP
    reg_val &= ~(MASK_ZC_DET_TIME | MASK_OTP_PROGRAM);
    reg_val |= zero_crossing << 6;

    DRV2605L_ERROR_CHECK(write_register_8(device, REG_CONTROL_4, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_calibration_time(
    const drv2605l_t *device,
    drv2605l_calibration_time_t *calibration_time
)
{
    // Verifica i parametri
    if (!device || !calibration_time)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_4, &reg_val));

    *calibration_time = (drv2605l_calibration_time_t)((reg_val & MASK_AUTO_CAL_TIME) >> 4);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_calibration_time(
    const drv2605l_t *device,
    const drv2605l_calibration_time_t calibration_time
)
{
    // Verifica i parametri
    if (!device || calibration_time > 3U)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_4, &reg_val));

    // OTP_PROGRAM resta a 0 per non programmare la memoria OTP
    reg_val &= ~(MASK_AUTO_CAL_TIME | MASK_OTP_PROGRAM);
    reg_val |= calibration_time << 4;

    DRV2605L_ERROR_CHECK(write_register_8(device, REG_CONTROL_4, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_otp_status(const drv2605l_t *device, uint8_t *programmed)
{
    // Verifica i parametri
    if (!device || !programmed)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_4, &reg_val));

    *programmed = (reg_val & MASK_OTP_STATUS) >> 2;

    return DRV2605L_ERR_OK;
}

// drv2605l_err_t drv2605l_program_otp(const drv2605l_t *device)
// {
//     // Verifica il parametro
//     if (!device)
//         return DRV2605L_ERR_INVALID_ARG;
//
//     // Legge il registro Control 4
//     uint8_t reg_val = 0U;
//     DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_4, &reg_val));
//
//     // La memoria OTP può essere programmata una sola volta
//     if (reg_val & MASK_OTP_STATUS)
//         return DRV2605L_ERR_INVALID_STATE;
//
//     // Avvia la programmazione dei registri da 0x16 a 0x1A (operazione irreversibile)
//     reg_val |= MASK_OTP_PROGRAM;
//     DRV2605L_ERROR_CHECK(write_register_8(device, REG_CONTROL_4, reg_val));
//
//     // Attende la fine della programmazione e ne verifica l'esito
//     device->platform->delay_ms(100U);
//     DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_4, &reg_val));
//
//     if (!(reg_val & MASK_OTP_STATUS))
//         return DRV2605L_ERR_FAIL;
//
//     return DRV2605L_ERR_OK;
// }

drv2605l_err_t drv2605l_get_auto_open_loop_count(
    const drv2605l_t *device,
    drv2605l_auto_open_loop_count_t *auto_open_loop_count
)
{
    // Verifica i parametri
    if (!device || !auto_open_loop_count)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_5, &reg_val));

    *auto_open_loop_count = (drv2605l_auto_open_loop_count_t)((reg_val & MASK_AUTO_OL_CNT) >> 6);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_auto_open_loop_count(
    const drv2605l_t *device,
    const drv2605l_auto_open_loop_count_t auto_open_loop_count
)
{
    // Verifica i parametri
    if (!device || auto_open_loop_count > 3U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = auto_open_loop_count << 6;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_5, MASK_AUTO_OL_CNT, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_lra_auto_open_loop(
    const drv2605l_t *device,
    uint8_t *lra_auto_open_loop
)
{
    // Verifica i parametri
    if (!device || !lra_auto_open_loop)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_5, &reg_val));

    *lra_auto_open_loop = (reg_val & MASK_LRA_AUTO_OPEN_LOOP) >> 5;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_lra_auto_open_loop(
    const drv2605l_t *device,
    const uint8_t lra_auto_open_loop
)
{
    // Verifica i parametri
    if (!device || lra_auto_open_loop > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = lra_auto_open_loop << 5;
    DRV2605L_ERROR_CHECK(
        update_register_8(device, REG_CONTROL_5, MASK_LRA_AUTO_OPEN_LOOP, reg_val)
    );

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_playback_interval(
    const drv2605l_t *device,
    drv2605l_playback_interval_t *playback_interval
)
{
    // Verifica i parametri
    if (!device || !playback_interval)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CONTROL_5, &reg_val));

    *playback_interval = (drv2605l_playback_interval_t)((reg_val & MASK_PLAYBACK_INTERVAL) >> 4);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_playback_interval(
    const drv2605l_t *device,
    const drv2605l_playback_interval_t playback_interval
)
{
    // Verifica i parametri
    if (!device || playback_interval > 1U)
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t reg_val = playback_interval << 4;
    DRV2605L_ERROR_CHECK(update_register_8(device, REG_CONTROL_5, MASK_PLAYBACK_INTERVAL, reg_val));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_lra_open_loop_frequency(const drv2605l_t *device, float *frequency_hz)
{
    // Verifica i parametri
    if (!device || !frequency_hz)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_OL_LRA_PERIOD, &reg_val));

    const uint8_t code = reg_val & MASK_OL_LRA_PERIOD;

    // Con il periodo a 0 la frequenza non è definita
    if (code == 0U)
        return DRV2605L_ERR_INVALID_STATE;

    *frequency_hz = 1e6f / ((float)code * 98.49f);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_lra_open_loop_frequency(
    const drv2605l_t *device,
    const float frequency_hz
)
{
    // Verifica i parametri
    if (!device || !(frequency_hz >= 125.0f && frequency_hz <= 300.0f))
        return DRV2605L_ERR_INVALID_ARG;

    const uint8_t code = (uint8_t)roundf(1e6f / (frequency_hz * 98.49f));

    DRV2605L_ERROR_CHECK(update_register_8(device, REG_OL_LRA_PERIOD, MASK_OL_LRA_PERIOD, code));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_supply_voltage(const drv2605l_t *device, float *voltage_v)
{
    // Verifica i parametri
    if (!device || !voltage_v)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_VBAT, &reg_val));

    *voltage_v = (float)reg_val * 5.6f / 255.0f;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_lra_period(const drv2605l_t *device, float *period_us)
{
    // Verifica i parametri
    if (!device || !period_us)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_LRA_PERIOD, &reg_val));

    *period_us = (float)reg_val * 98.46f;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_lra_frequency(const drv2605l_t *device, float *frequency_hz)
{
    // Verifica i parametri
    if (!device || !frequency_hz)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_LRA_PERIOD, &reg_val));

    // Senza una misura il periodo vale 0
    if (reg_val == 0U)
        return DRV2605L_ERR_INVALID_STATE;

    *frequency_hz = 1e6f / ((float)reg_val * 98.46f);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_lra_auto_open_loop_frequency(
    const drv2605l_t *device,
    float *frequency_hz
)
{
    // Verifica i parametri
    if (!device || !frequency_hz)
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x1A, 0x1E]
    // 0x1A : Registro Feedback Control data[0]
    // 0x1B : Registro Control 1 data[1]
    // 0x1C : Registro Control 2 data[2] (non usato)
    // 0x1D : Registro Control 3 data[3] (non usato)
    // 0x1E : Registro Control 4 data[4]
    uint8_t data[5] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_FEEDBACK, sizeof(data), data));

    if (!(data[0] & MASK_N_ERM_LRA))
        return DRV2605L_ERR_INVALID_STATE;

    // Tempo minimo di rilevamento dello zero crossing in us per ogni codice
    static const float zero_crossing_us[] = {100.0f, 200.0f, 300.0f, 390.0f};

    const float drive_us = 500.0f + 100.0f * (float)(data[1] & MASK_DRIVE_TIME);
    const float zc_us    = zero_crossing_us[(data[4] & MASK_ZC_DET_TIME) >> 6];

    // Il semiperiodo è il drive time meno il tempo di rilevamento dello zero crossing
    *frequency_hz = 1e6f / (2.0f * (drive_us - zc_us));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_run_auto_calibration(
    const drv2605l_t *device,
    const uint32_t timeout_ms,
    uint8_t *diag_result,
    drv2605l_calibration_t *calibration
)
{
    // Verifica i parametri
    if (!device || !diag_result || !calibration)
        return DRV2605L_ERR_INVALID_ARG;

    // Salva la modalità attuale per ripristinarla al termine
    uint8_t previous_mode = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_MODE, &previous_mode));

    // Esce dallo standby, imposta la modalità calibrazione e avvia la procedura
    DRV2605L_ERROR_CHECK(write_register_8(device, REG_MODE, DRV2605L_MODE_AUTO_CALIBRATION));
    DRV2605L_ERROR_CHECK(write_register_8(device, REG_GO, MASK_GO));

    const drv2605l_err_t err = wait_go(device, timeout_ms);

    // In caso di timeout interrompe la procedura
    if (err == DRV2605L_ERR_TIMEOUT)
        DRV2605L_ERROR_CHECK(write_register_8(device, REG_GO, 0U));

    // Ripristina la modalità precedente
    DRV2605L_ERROR_CHECK(write_register_8(device, REG_MODE, previous_mode));

    if (err != DRV2605L_ERR_OK)
        return err;

    // Legge l'esito della calibrazione
    uint8_t status = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_STATUS, &status));

    *diag_result = (status & MASK_DIAG_RESULT) >> 3;

    DRV2605L_ERROR_CHECK(drv2605l_get_calibration(device, calibration));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_calibration(
    const drv2605l_t *device,
    drv2605l_calibration_t *calibration
)
{
    // Verifica i parametri
    if (!device || !calibration)
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x18, 0x1A]
    // 0x18 : Registro Auto-Calibration Compensation Result data[0]
    // 0x19 : Registro Auto-Calibration Back-EMF Result data[1]
    // 0x1A : Registro Feedback Control data[2]
    uint8_t data[3] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_CAL_COMP, sizeof(data), data));

    calibration->compensation = data[0];
    calibration->bemf         = data[1];
    calibration->bemf_gain    = (drv2605l_bemf_gain_t)(data[2] & MASK_BEMF_GAIN);

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_set_calibration(
    const drv2605l_t *device,
    const drv2605l_calibration_t *calibration
)
{
    // Verifica i parametri
    if (!device || !calibration || calibration->bemf_gain > 3U)
        return DRV2605L_ERR_INVALID_ARG;

    // Scrive i registri [0x18, 0x1A]
    // 0x18 : Registro Auto-Calibration Compensation Result data[0]
    // 0x19 : Registro Auto-Calibration Back-EMF Result data[1]
    // 0x1A : Registro Feedback Control data[2]
    uint8_t data[3] = {calibration->compensation, calibration->bemf, 0U};

    DRV2605L_ERROR_CHECK(read_register_8(device, REG_FEEDBACK, &data[2]));

    data[2] &= ~MASK_BEMF_GAIN;
    data[2] |= calibration->bemf_gain;

    DRV2605L_ERROR_CHECK(write_register_burst(device, REG_CAL_COMP, sizeof(data), data));

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_calibration_compensation(const drv2605l_t *device, float *factor)
{
    // Verifica i parametri
    if (!device || !factor)
        return DRV2605L_ERR_INVALID_ARG;

    uint8_t reg_val = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_CAL_COMP, &reg_val));

    *factor = 1.0f + (float)reg_val / 255.0f;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_get_calibration_bemf(const drv2605l_t *device, float *voltage_v)
{
    // Verifica i parametri
    if (!device || !voltage_v)
        return DRV2605L_ERR_INVALID_ARG;

    // Legge i registri [0x19, 0x1A]
    // 0x19 : Registro Auto-Calibration Back-EMF Result data[0]
    // 0x1A : Registro Feedback Control data[1]
    uint8_t data[2] = {0U};
    DRV2605L_ERROR_CHECK(read_register_burst(device, REG_CAL_BEMF, sizeof(data), data));

    // Guadagno del back-EMF per ogni codice, diverso per ERM e LRA
    static const float erm_gain[] = {0.255f, 0.7875f, 1.365f, 3.0f};
    static const float lra_gain[] = {3.75f, 7.5f, 15.0f, 22.5f};

    const uint8_t code = data[1] & MASK_BEMF_GAIN;
    const float gain   = (data[1] & MASK_N_ERM_LRA) ? lra_gain[code] : erm_gain[code];

    *voltage_v = (float)data[0] / 255.0f * 1.22f / gain;

    return DRV2605L_ERR_OK;
}

drv2605l_err_t drv2605l_run_diagnostics(
    const drv2605l_t *device,
    const uint32_t timeout_ms,
    drv2605l_status_t *status
)
{
    // Verifica i parametri
    if (!device || !status)
        return DRV2605L_ERR_INVALID_ARG;

    // Salva la modalità attuale per ripristinarla al termine
    uint8_t previous_mode = 0U;
    DRV2605L_ERROR_CHECK(read_register_8(device, REG_MODE, &previous_mode));

    // Esce dallo standby, imposta la modalità diagnostica e avvia la procedura
    DRV2605L_ERROR_CHECK(write_register_8(device, REG_MODE, DRV2605L_MODE_DIAGNOSTICS));
    DRV2605L_ERROR_CHECK(write_register_8(device, REG_GO, MASK_GO));

    const drv2605l_err_t err = wait_go(device, timeout_ms);

    // In caso di timeout interrompe la procedura
    if (err == DRV2605L_ERR_TIMEOUT)
        DRV2605L_ERROR_CHECK(write_register_8(device, REG_GO, 0U));

    // Ripristina la modalità precedente
    DRV2605L_ERROR_CHECK(write_register_8(device, REG_MODE, previous_mode));

    if (err != DRV2605L_ERR_OK)
        return err;

    // Legge l'esito della diagnostica e i flag di protezione
    return drv2605l_get_status(device, status);
}
