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
#include "hardware/clocks.h"
#include "hardware/gpio.h"
#include "hardware/i2c.h"
#include "hardware/pwm.h"
#include "pico/stdlib.h"

#include <stdio.h>

#define I2C_PORT        i2c1   // Bus I2C
#define I2C_PIN_SDA     26     // SDA
#define I2C_PIN_SCL     27     // SCL
#define I2C_BAUDRATE_HZ 100000 // 100 kHz (massimo 400 kHz)
#define I2C_TIMEOUT_US  10000  // Timeout I2C in us
#define EN_PIN          28     // Pin EN utilizzato solo se collegato a un GPIO

#define PWM_PIN          22    // GPIO collegato al pin IN/TRIG
#define PWM_FREQUENCY_HZ 20000 // Frequenza del PWM (da 10 a 250 kHz)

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

/**
 * @brief Configura il PWM sul pin collegato a IN/TRIG.
 *
 * @return                            Numero di passi di un periodo del PWM.
 */
static uint32_t trig_pwm_init(void)
{
    // Collega il pin al controller PWM hardware
    gpio_set_function(PWM_PIN, GPIO_FUNC_PWM);

    // Ottiene lo slice PWM che controlla il pin
    const uint slice = pwm_gpio_to_slice_num(PWM_PIN);

    // Calcola i passi di un periodo in base al clock di sistema
    const uint32_t steps = clock_get_hz(clk_sys) / PWM_FREQUENCY_HZ;

    // Imposta il valore massimo del contatore, raggiunto il quale riparte da 0
    pwm_set_wrap(slice, (uint16_t)(steps - 1U));

    // Mantiene l'uscita bassa finché non viene impostato il duty cycle
    pwm_set_gpio_level(PWM_PIN, 0);

    // Avvia il PWM
    pwm_set_enabled(slice, true);

    return steps;
}

/**
 * @brief Imposta il duty cycle del PWM.
 *
 * @param[in] steps                   Numero di passi di un periodo del PWM.
 * @param[in] duty_percent            Duty cycle in percentuale [0, 100].
 */
static void trig_pwm_set_duty(const uint32_t steps, const uint32_t duty_percent)
{
    pwm_set_gpio_level(PWM_PIN, (uint16_t)(steps * duty_percent / 100U));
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

    // Imposta il motore fermo (PWM 50%)
    const uint32_t steps = trig_pwm_init();
    trig_pwm_set_duty(steps, 50U);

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

    // Imposta l'ingresso bidirezionale: 0% frena, 50% ferma il motore, 100% massima intensità
    err = drv2605l_set_bidir_input(&device, 1U);
    printf("Set bidirectional input: %d (expected: 0)\n", err);

    // Imposta il pin IN/TRIG come ingresso PWM
    err = drv2605l_set_analog_input(&device, 0U);
    printf("Set analog input: %d (expected: 0)\n", err);

    // Imposta la modalità PWM
    err = drv2605l_set_mode(&device, DRV2605L_MODE_PWM_ANALOG_INPUT);
    printf("Set mode: %d (expected: 0)\n", err);

    while (true)
    {
        // Aumenta il duty cycle dal 50% al 100%
        printf("Ramp up\n");

        for (uint32_t duty = 50U; duty <= 100U; duty++)
        {
            trig_pwm_set_duty(steps, duty);
            sleep_ms(40);
        }

        printf("Full intensity\n");
        sleep_ms(1000);

        // Riporta il duty cycle al 50% per fermare il motore
        printf("Ramp down\n");

        for (uint32_t duty = 100U; duty >= 50U; duty--)
        {
            trig_pwm_set_duty(steps, duty);
            sleep_ms(40);
        }

        sleep_ms(2000);
    }
}
