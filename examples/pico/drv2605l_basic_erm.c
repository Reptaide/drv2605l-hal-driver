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
#define EN_PIN          28     // Pin EN utilizzato solo se collegato a un GPIO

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

    // Imposta la libreria per gli effetti. La libreria A è pensata per gli ERM in open-loop
    err = drv2605l_set_library(&device, DRV2605L_LIBRARY_A);
    printf("Set library: %d (expected: 0)\n", err);

    // Legge la tensione effettiva
    float voltage_v = 0.0f;
    drv2605l_get_erm_open_loop_voltage(&device, &voltage_v);
    printf("ERM open-loop voltage: %.2f V\n", voltage_v);

    // Una sequenza contiene al massimo 8 elementi tra effetti o pause,
    // queste ultime da 10 ms a 1270 ms con step da 10 ms
    const drv2605l_sequence_item_t sequence[] = {
        {.effect = DRV2605L_EFFECT_STRONG_CLICK_100},
        {.delay_ms = 300U},
        {.effect = DRV2605L_EFFECT_DOUBLE_CLICK_100},
        {.delay_ms = 300U},
        {.effect = DRV2605L_EFFECT_STRONG_BUZZ_100},
    };

    while (true)
    {
        // Riproduce un singolo effetto
        printf("Single effect: strong click\n");
        err = drv2605l_play_effect(&device, DRV2605L_EFFECT_STRONG_CLICK_100);
        printf("Play single effect: %d (expected: 0)\n", err);

        // Attende la fine dell'effetto (al massimo 1 s)
        err = drv2605l_wait_playback(&device, 1000U);
        printf("Wait playback: %d (expected: 0)\n", err);

        // Pausa tra un effetto e un altro
        sleep_ms(1000);

        // Riproduce un altro effetto della stessa libreria
        printf("Single effect: soft bump\n");
        err = drv2605l_play_effect(&device, DRV2605L_EFFECT_SOFT_BUMP_100);
        printf("Play single effect: %d (expected: 0)\n", err);

        // Attende la fine dell'effetto (al massimo 1 s)
        err = drv2605l_wait_playback(&device, 1000U);
        printf("Wait playback: %d (expected: 0)\n", err);

        // Pausa tra un effetto e un altro
        sleep_ms(1000);

        // Riscrive la sequenza a ogni giro, perché play_effect ne sovrascrive i primi slot
        printf("Sequence: strong click, pause, double click, pause, strong buzz\n");
        err = drv2605l_set_sequence(&device, sequence, count_of(sequence));
        printf("Set sequence: %d (expected: 0)\n", err);

        // Avvia la riproduzione della sequenza
        err = drv2605l_play_sequence(&device);
        printf("Play sequence: %d (expected: 0)\n", err);

        // Attende la fine della sequenza (al massimo 3 s)
        err = drv2605l_wait_playback(&device, 3000U);
        printf("Wait playback: %d (expected: 0)\n", err);
        sleep_ms(2000);
    }
}
