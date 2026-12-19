/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2026 Reptaide.
 *
 * Released under the terms of the MIT License.
 * See LICENSE in the root of this repository for the full license text.
 */

#include "drv2605l_core.h"
#include "drv2605l_platform.h"
#include "hardware/gpio.h"
#include "hardware/i2c.h"
#include "pico/stdlib.h"

#include <stdio.h>

#define I2C_PORT        i2c1   // Bus I2C
#define I2C_PIN_SDA     26     // SDA
#define I2C_PIN_SCL     27     // SCL
#define I2C_BAUDRATE_HZ 100000 // 100 kHz (massimo 400 kHz)
#define I2C_TIMEOUT_US  10000  // Timeout I2C in us
#define EN_PIN          21     // Pin EN utilizzato solo se collegato a un GPIO

// Caratteristiche di un ERM da sostituire con quelle del proprio motore
#define ERM_VOLTAGE_V 2.5f // Tensione nominale in V

/**
 * @brief Inizializza il bus I2C con i relativi pin.
 */
static void i2c_bus_init(void)
{
    // Inizializza il bus I2C
    i2c_init(I2C_PORT, I2C_BAUDRATE_HZ);

    // Collega i pin alla periferica hardware I2C
    gpio_set_function(I2C_PIN_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_PIN_SCL, GPIO_FUNC_I2C);

    // Abilita i pull-up interni, deboli: quelli esterni sono di solito sulla breakout
    gpio_pull_up(I2C_PIN_SDA);
    gpio_pull_up(I2C_PIN_SCL);
}

/**
 * @brief Abilita il dispositivo portando alto il pin EN.
 *
 * Funzione da non usare se il pin EN è collegato all'alimentazione 3V3.
 *
 * @param[in] pin                     GPIO a cui è collegato il pin EN.
 */
static __unused void power_on(const uint8_t pin)
{
    // Inizializza il GPIO
    gpio_init(pin);

    // Imposta il pin come output
    gpio_set_dir(pin, GPIO_OUT);

    // Porta lo stato del pin alto
    gpio_put(pin, true);

    // Attende che il dispositivo sia pronto (necessita almeno di 250 us)
    sleep_ms(1);
}

int main(void)
{
    // Inizializza le interfacce di I/O
    stdio_init_all();

    // Attende la pressione di un tasto da parte dell'utente prima di iniziare l'esempio
    while (getchar_timeout_us(1000000U) == PICO_ERROR_TIMEOUT)
        printf("Press any key to start\n");

    // Inizializza il bus I2C, da configurare prima di drv2605l_init_hal
    i2c_bus_init();

    // Inizializza l'interfaccia hardware e la collega al bus I2C
    drv2605l_t device  = {0};
    drv2605l_hal_t hal = {0};
    drv2605l_init_hal(&device, &hal, I2C_PORT, I2C_TIMEOUT_US);

    // Decommentare se EN è collegato a EN_PIN e non a 3V3
    // power_on(EN_PIN);

    // Inizializza il core della libreria
    drv2605l_err_t err = drv2605l_init_core(&device);
    printf("Init core: %d (expected: 0)\n", err);

    // Ferma l'esempio se il dispositivo non è stato inizializzato
    if (err != DRV2605L_ERR_OK)
    {
        printf("Init core failed: check power, wiring and EN, then reset\n");

        while (true)
            sleep_ms(1000);
    }

    // Imposta il tipo di attuatore: ERM
    err = drv2605l_set_actuator(&device, DRV2605L_ACTUATOR_ERM);
    printf("Set actuator: %d (expected: 0)\n", err);

    // Imposta la modalità open-loop
    err = drv2605l_set_erm_open_loop(&device, 1U);
    printf("Set ERM open-loop: %d (expected: 0)\n", err);

    // Imposta la tensione nominale
    err = drv2605l_set_erm_open_loop_voltage(&device, ERM_VOLTAGE_V);
    printf("Set ERM open-loop voltage: %d (expected: 0)\n", err);

    // Imposta il formato signed: 0 ferma il motore, 127 è la massima intensità, i negativi frenano
    err = drv2605l_set_rtp_format(&device, 0U);
    printf("Set RTP format: %d (expected: 0)\n", err);

    // Azzera il valore RTP
    err = drv2605l_set_rtp(&device, 0);
    printf("Set RTP: %d (expected: 0)\n", err);

    // Imposta la modalità Real-Time Playback
    err = drv2605l_set_mode(&device, DRV2605L_MODE_REAL_TIME_PLAYBACK);
    printf("Set mode: %d (expected: 0)\n", err);

    while (true)
    {
        // Aumenta l'intensità da 0 al massimo
        printf("Ramp up\n");

        for (int16_t value = 0; value <= 127; value++)
        {
            err = drv2605l_set_rtp(&device, value);

            if (err != DRV2605L_ERR_OK)
                printf("Set RTP: %d (expected: 0)\n", err);
            sleep_ms(20);
        }

        // Legge la tensione di alimentazione
        float supply_v = 0.0f;
        drv2605l_get_supply_voltage(&device, &supply_v);
        printf("Full intensity | Supply voltage: %.2f V\n", supply_v);
        sleep_ms(1000);

        // Riduce l'intensità fino a fermare il motore
        printf("Ramp down\n");

        for (int16_t value = 127; value >= 0; value--)
        {
            err = drv2605l_set_rtp(&device, value);

            if (err != DRV2605L_ERR_OK)
                printf("Set RTP: %d (expected: 0)\n", err);
            sleep_ms(20);
        }

        // Genera tre impulsi a metà intensità, di 150 ms ciascuno
        printf("Pulses at half intensity\n");

        for (uint8_t i = 0U; i < 3U; i++)
        {
            err = drv2605l_set_rtp(&device, 64);

            if (err != DRV2605L_ERR_OK)
                printf("Set RTP: %d (expected: 0)\n", err);

            sleep_ms(150);

            err = drv2605l_set_rtp(&device, 0);

            if (err != DRV2605L_ERR_OK)
                printf("Set RTP: %d (expected: 0)\n", err);

            sleep_ms(150);
        }

        sleep_ms(2000);
    }
}
