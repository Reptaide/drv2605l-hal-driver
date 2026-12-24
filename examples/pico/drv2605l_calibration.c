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

// Definisce il tipo di attuatore da calibrare: DRV2605L_ACTUATOR_ERM o DRV2605L_ACTUATOR_LRA
#define ACTUATOR DRV2605L_ACTUATOR_ERM

// Caratteristiche degli attuatori da sostituire con quelle del proprio motore. In
// closed-loop la tensione massima deve rimanere sotto l'alimentazione (es. 3V3)
#define ERM_VOLTAGE_V    2.5f   // Tensione nominale dell'ERM in V
#define ERM_CLAMP_V      3.0f   // Tensione massima dell'ERM in V
#define LRA_VOLTAGE_V    2.0f   // Tensione nominale dell'LRA in V RMS
#define LRA_CLAMP_V      3.0f   // Tensione massima dell'LRA in V
#define LRA_FREQUENCY_HZ 205.0f // Frequenza di risonanza dell'LRA in Hz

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
 * @brief Configura tensioni e drive time dell'attuatore in closed-loop.
 *
 * @param[in] device                  Dispositivo DRV2605L.
 */
static void configure_actuator(const drv2605l_t *device)
{
    // Imposta il tipo di attuatore
    drv2605l_err_t err = drv2605l_set_actuator(device, ACTUATOR);
    printf("\nSet actuator: %d (expected: 0)\n", err);

    if (ACTUATOR == DRV2605L_ACTUATOR_LRA)
    {
        // Imposta la tensione nominale
        err = drv2605l_set_lra_rated_voltage(device, LRA_VOLTAGE_V, LRA_FREQUENCY_HZ);
        printf("Set LRA rated voltage: %d (expected: 0)\n", err);

        // Imposta la tensione massima
        err = drv2605l_set_lra_clamp_voltage(device, LRA_CLAMP_V);
        printf("Set LRA clamp voltage: %d (expected: 0)\n", err);

        // Imposta il drive time calcolandolo dalla frequenza di risonanza
        err = drv2605l_set_drive_time_from_frequency(device, LRA_FREQUENCY_HZ);
        printf("Set drive time: %d (expected: 0)\n", err);

        // Legge le tensioni effettive
        float rated_v = 0.0f;
        float clamp_v = 0.0f;
        drv2605l_get_lra_rated_voltage(device, LRA_FREQUENCY_HZ, &rated_v);
        drv2605l_get_lra_clamp_voltage(device, &clamp_v);
        printf("Actuator: LRA | Rated: %.2f V RMS | Clamp: %.2f V\n", rated_v, clamp_v);
    } else
    {
        // Imposta la modalità closed-loop, richiesta dalla calibrazione
        err = drv2605l_set_erm_open_loop(device, 0U);
        printf("Set ERM open-loop: %d (expected: 0)\n", err);

        // Imposta la tensione nominale
        err = drv2605l_set_erm_rated_voltage(device, ERM_VOLTAGE_V);
        printf("Set ERM rated voltage: %d (expected: 0)\n", err);

        // Imposta la tensione massima
        err = drv2605l_set_erm_clamp_voltage(device, ERM_CLAMP_V);
        printf("Set ERM clamp voltage: %d (expected: 0)\n", err);

        // Legge le tensioni effettive
        float rated_v = 0.0f;
        float clamp_v = 0.0f;
        drv2605l_get_erm_rated_voltage(device, &rated_v);
        drv2605l_get_erm_clamp_voltage(device, &clamp_v);
        printf("Actuator: ERM | Rated: %.2f V | Clamp: %.2f V\n", rated_v, clamp_v);
    }

    // Legge i parametri utilizzati dalla calibrazione
    uint16_t drive_time_us                       = 0U;
    drv2605l_calibration_time_t calibration_time = DRV2605L_CALIBRATION_TIME_150_350_MS;
    drv2605l_loop_gain_t loop_gain               = DRV2605L_LOOP_GAIN_LOW;
    drv2605l_brake_factor_t brake_factor         = DRV2605L_BRAKE_FACTOR_1X;
    drv2605l_get_drive_time(device, &drive_time_us);
    drv2605l_get_calibration_time(device, &calibration_time);
    drv2605l_get_loop_gain(device, &loop_gain);
    drv2605l_get_brake_factor(device, &brake_factor);
    printf(
        "Drive time: %u us | Calibration time: %u | Loop gain: %u | Brake factor: %u\n",
        drive_time_us,
        calibration_time,
        loop_gain,
        brake_factor
    );
}

/**
 * @brief Legge e stampa i valori della calibrazione presenti nel dispositivo.
 *
 * @param[in] device                  Dispositivo DRV2605L.
 * @param[in] label                   Testo stampato prima dei valori.
 */
static void print_calibration(const drv2605l_t *device, const char *label)
{
    // Legge i valori della calibrazione
    drv2605l_calibration_t calibration = {0};
    drv2605l_get_calibration(device, &calibration);

    // Converte i valori in grandezze leggibili
    float factor = 0.0f;
    float bemf_v = 0.0f;
    drv2605l_get_calibration_compensation(device, &factor);
    drv2605l_get_calibration_bemf(device, &bemf_v);
    printf(
        "%s | Compensation: %u (factor %.3f) | Back-EMF: %u (%.3f V) | Back-EMF gain: %u\n",
        label,
        calibration.compensation,
        factor,
        calibration.bemf,
        bemf_v,
        calibration.bemf_gain
    );
}

/**
 * @brief Riproduce un effetto lungo e stampa le misure disponibili solo durante la riproduzione.
 *
 * @param[in] device                  Dispositivo DRV2605L.
 */
static void print_playback_measures(const drv2605l_t *device)
{
    // Imposta la libreria per gli effetti, adatta all'attuatore in closed-loop
    const drv2605l_library_t library =
        (ACTUATOR == DRV2605L_ACTUATOR_LRA) ? DRV2605L_LIBRARY_LRA : DRV2605L_LIBRARY_B;
    drv2605l_err_t err = drv2605l_set_library(device, library);
    printf("\nSet library: %d (expected: 0)\n", err);

    // Riproduce un effetto di 1 s, perché le misure richiedono il motore in funzione
    err = drv2605l_play_effect(device, DRV2605L_EFFECT_ALERT_1000_MS_100);
    printf("Play single effect: %d (expected: 0)\n", err);

    // Attende che l'attuatore si stabilizzi
    sleep_ms(300);

    // Legge la tensione di alimentazione
    float supply_v = 0.0f;
    drv2605l_get_supply_voltage(device, &supply_v);
    printf("Supply voltage during playback: %.2f V\n", supply_v);

    // Legge la frequenza di risonanza
    if (ACTUATOR == DRV2605L_ACTUATOR_LRA)
    {
        float frequency_hz = 0.0f;
        drv2605l_get_lra_frequency(device, &frequency_hz);
        printf("Measured LRA frequency: %.1f Hz (set: %.1f Hz)\n", frequency_hz, LRA_FREQUENCY_HZ);
    }

    // Attende la fine dell'effetto (al massimo 2 s)
    err = drv2605l_wait_playback(device, 2000U);
    printf("Wait playback: %d (expected: 0)\n", err);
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

    // Configura l'attuatore in base al tipo selezionato
    configure_actuator(&device);

    // Legge i valori prima della calibrazione
    print_calibration(&device, "Before calibration");

    // Esegue la calibrazione automatica
    uint8_t diag_result                = 0U;
    drv2605l_calibration_t calibration = {0};
    err = drv2605l_run_auto_calibration(&device, 3000U, &diag_result, &calibration);
    printf(
        "\nAuto calibration: %d (expected: 0) | Diagnostic: %u (expected: 0)\n",
        err,
        diag_result
    );

    // Ferma l'esempio se la calibrazione fallisce
    if (err != DRV2605L_ERR_OK || diag_result != 0U)
    {
        printf("Auto calibration failed\n");

        while (true)
            sleep_ms(1000);
    }

    // Legge i valori dopo la calibrazione
    print_calibration(&device, "After calibration");

    // Esegue la diagnostica: verifica che l'attuatore sia collegato e non in cortocircuito
    drv2605l_status_t status = {0};
    err                      = drv2605l_run_diagnostics(&device, 3000U, &status);
    printf("\nDiagnostics: %d (expected: 0) | Fault: %u (expected: 0)\n", err, status.diag_result);
    printf(
        "Overcurrent: %u (expected: 0) | Overtemperature: %u (expected: 0)\n",
        status.oc_detect,
        status.over_temp
    );

    // Ferma l'esempio se la diagnostica fallisce
    if (err != DRV2605L_ERR_OK || status.diag_result != 0U)
    {
        // Un cortocircuito sulle uscite attiva anche la sovracorrente
        if (err != DRV2605L_ERR_OK)
            printf("Diagnostics failed\n");

        else if (status.oc_detect != 0U)
            printf("Diagnostics failed: probable short circuit on the actuator outputs\n");

        else
            printf("Diagnostics failed: actuator missing, disconnected or out of range\n");

        while (true)
            sleep_ms(1000);
    }

    // Verifica il motore con i valori appena calcolati
    print_playback_measures(&device);

    // Fine dell'esempio
    while (true)
        sleep_ms(1000);
}
