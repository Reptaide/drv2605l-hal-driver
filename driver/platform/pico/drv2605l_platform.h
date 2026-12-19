/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2026 Reptaide.
 *
 * Released under the terms of the MIT License.
 * See LICENSE in the root of this repository for the full license text.
 */

#ifndef DRV2605L_PLATFORM_H
#define DRV2605L_PLATFORM_H

#include "drv2605l_core.h"
#include "hardware/i2c.h"

#ifdef __cplusplus
extern "C" {
#endif

    /**
     * @brief Definisce la descrizione hardware del dispositivo sul pico.
     *
     * Va dichiarata globale, static o nel main: il driver la usa per tutta l'esecuzione.
     */
    typedef struct {
        i2c_inst_t *i2c;
        uint32_t i2c_timeout_us;
    } drv2605l_hal_t;

    /**
     * @brief Inizializza l'interfaccia hardware del dispositivo.
     *
     * Il bus I2C e i suoi pin devono essere già configurati con i2c_init e gpio_set_function.
     *
     * @param[out] device                 Dispositivo DRV2605L.
     * @param[out] hal                    Descrizione hardware del dispositivo.
     * @param[in]  i2c                    Bus I2C a cui è collegato il dispositivo.
     * @param[in]  i2c_timeout_us         Tempo massimo di ogni transazione I2C in us.
     * @retval DRV2605L_ERR_OK            Successo.
     * @retval DRV2605L_ERR_INVALID_ARG   Parametri non validi.
     */
    drv2605l_err_t drv2605l_init_hal(
        drv2605l_t *device,
        drv2605l_hal_t *hal,
        i2c_inst_t *i2c,
        const uint32_t i2c_timeout_us
    );

#ifdef __cplusplus
}
#endif

#endif // DRV2605L_PLATFORM_H
