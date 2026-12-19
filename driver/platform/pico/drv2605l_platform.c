/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2026 Reptaide.
 *
 * Released under the terms of the MIT License.
 * See LICENSE in the root of this repository for the full license text.
 */

#include "drv2605l_platform.h"

#include "hardware/i2c.h"
#include "pico/time.h"

#include <string.h>

/**
 * @brief Legge N registri consecutivi tramite il bus I2C del pico.
 *
 * @param[in]  context                Descrizione hardware del dispositivo.
 * @param[in]  reg                    Indirizzo del primo registro.
 * @param[in]  length                 Numero di registri da leggere.
 * @param[out] data                   Dati letti.
 * @retval DRV2605L_ERR_OK            Successo.
 * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
 * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
 * @retval DRV2605L_ERR_TIMEOUT       Transazione non completata entro il tempo massimo.
 */
static drv2605l_err_t i2c_read_register(
    void *context,
    const uint8_t reg,
    const uint8_t length,
    uint8_t *data
)
{
    // Verifica i parametri
    if (!context || !data || length == 0U)
        return DRV2605L_ERR_INVALID_ARG;

    const drv2605l_hal_t *hal = (const drv2605l_hal_t *)context;

    // Seleziona il registro da leggere. Senza lo stop (nostop a true) la lettura parte con
    // un repeated start, quindi scrittura e lettura avvengono senza interruzioni sul bus
    int ret =
        i2c_write_timeout_us(hal->i2c, DRV2605L_I2C_ADDRESS, &reg, 1U, true, hal->i2c_timeout_us);

    if (ret == PICO_ERROR_TIMEOUT)
        return DRV2605L_ERR_TIMEOUT;

    if (ret != 1)
        return DRV2605L_ERR_FAIL;

    // Il dispositivo invia i registri in sequenza, a partire da reg
    ret = i2c_read_timeout_us(
        hal->i2c,
        DRV2605L_I2C_ADDRESS,
        data,
        length,
        false,
        hal->i2c_timeout_us
    );

    if (ret == PICO_ERROR_TIMEOUT)
        return DRV2605L_ERR_TIMEOUT;

    if (ret != (int)length)
        return DRV2605L_ERR_FAIL;

    return DRV2605L_ERR_OK;
}

/**
 * @brief Scrive N registri consecutivi tramite il bus I2C del pico.
 *
 * @param[in] context                 Descrizione hardware del dispositivo.
 * @param[in] reg                     Indirizzo del primo registro.
 * @param[in] length                  Numero di registri da scrivere [1, 35].
 * @param[in] data                    Dati da scrivere.
 * @retval DRV2605L_ERR_OK            Successo.
 * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
 * @retval DRV2605L_ERR_FAIL          Errore di comunicazione I2C.
 * @retval DRV2605L_ERR_TIMEOUT       Transazione non completata entro il tempo massimo.
 */
static drv2605l_err_t i2c_write_register(
    void *context,
    const uint8_t reg,
    const uint8_t length,
    const uint8_t *data
)
{
    // Verifica i parametri
    if (!context || !data || length == 0U || length > 35U)
        return DRV2605L_ERR_INVALID_ARG;

    const drv2605l_hal_t *hal = (const drv2605l_hal_t *)context;

    // Alloca un buffer di 36 byte: 1 byte per il registro + 35 byte per i dati
    uint8_t tx_buffer[36] = {0U};

    // Popola il buffer: prima il registro, poi i dati
    tx_buffer[0] = reg;
    memcpy(&tx_buffer[1], data, length);

    const int ret = i2c_write_timeout_us(
        hal->i2c,
        DRV2605L_I2C_ADDRESS,
        tx_buffer,
        length + 1U,
        false,
        hal->i2c_timeout_us
    );

    if (ret == PICO_ERROR_TIMEOUT)
        return DRV2605L_ERR_TIMEOUT;

    if (ret != (int)length + 1)
        return DRV2605L_ERR_FAIL;

    return DRV2605L_ERR_OK;
}

/**
 * @brief Attende il tempo indicato in ms.
 *
 * @param[in] ms                      Tempo di attesa in ms.
 */
static void delay_ms(const uint32_t ms) { sleep_ms(ms); }

static const drv2605l_platform_t drv2605l_platform = {
    .i2c_read  = i2c_read_register,
    .i2c_write = i2c_write_register,
    .delay_ms  = delay_ms,
};

drv2605l_err_t drv2605l_init_hal(
    drv2605l_t *device,
    drv2605l_hal_t *hal,
    i2c_inst_t *i2c,
    const uint32_t i2c_timeout_us
)
{
    // Verifica i parametri
    if (!device || !hal || !i2c || i2c_timeout_us == 0U)
        return DRV2605L_ERR_INVALID_ARG;

    // Imposta i campi della descrizione hardware
    hal->i2c            = i2c;
    hal->i2c_timeout_us = i2c_timeout_us;

    // Collega la descrizione hardware e le funzioni della platform al dispositivo
    device->context  = hal;
    device->platform = &drv2605l_platform;

    return DRV2605L_ERR_OK;
}
