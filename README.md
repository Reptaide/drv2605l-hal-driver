# :package: DRV2605L HAL Driver Library
HAL Driver Library for the DRV2605L haptic driver, for ERM and LRA actuators:
- **ERM** (Eccentric Rotating Mass): a DC motor with an off-center weight, which vibrates as it spins.
- **LRA** (Linear Resonant Actuator): a mass on a spring that moves back and forth, driven at its resonant frequency.

This driver has been developed to be hardware-independent.
This way, the functions present in the `core` can be used as-is on any other microcontroller.
The only functions that need to be adapted are those contained in the `platform` folder, as these are the ones that interface with and depend on the hardware.
Currently, only the `pico` implementation is available, based on the Pico SDK, for RP2040 and RP2350 boards.

The library is not thread-safe: use the device from one task or core only. The I2C address is fixed (0x5A), so each I2C bus can host only one device.

## :clipboard: Requirements

### Core
- C99 or later. The headers can also be included from C++11 or later.
- Only the C standard library: `stdint.h` and `math.h` (`roundf`, `sqrtf`), so the math library (`m`) must be linked.

### Pico platform
- Pico SDK 2.3.1, the version the driver has been developed and tested with.
- C11 or later, as required by the Pico SDK.
- The `hardware_i2c` and `pico_time` libraries of the Pico SDK.

### Examples
- The same requirements as the Pico platform.
- The `pico_stdlib` library of the Pico SDK. `drv2605l_pwm_input.c` also needs `hardware_pwm`.

## :sparkles: Features
- 123 built-in effects, with 6 ROM libraries for ERM and 1 for LRA.
- Sequences of up to 8 effects and pauses.
- Real-Time Playback (RTP): intensity written directly over I2C.
- PWM or analog input and external trigger on the IN/TRIG pin.
- Audio-to-vibe (requires a 1 µF capacitor in series on IN/TRIG).
- Open-loop and closed-loop drive.
- Automatic calibration and actuator diagnostics.
- Supply voltage and LRA resonant frequency readings.

> [!WARNING]
> Programming the OTP memory is not available: `drv2605l_program_otp` is left commented out in the `core`, as a reference. The OTP memory can be written only once, the operation cannot be undone, and VDD must be between 4.0 V and 4.4 V while programming. With the wiring shown below, VDD is 3.3 V: too low to program it properly. To keep the calibration across power cycles, store the values printed by `drv2605l_calibration.c` and write them back at startup with `drv2605l_set_calibration`. `drv2605l_get_otp_status` tells whether the OTP memory has already been programmed.

## :bulb: Examples
To get started with the driver, check out the `examples` folder for practical usage references.

| Example | What it shows | Wiring |
|---|---|---|
| `drv2605l_basic_erm.c` | ERM in open-loop: single effects and a sequence | [ERM](#erm) |
| `drv2605l_basic_lra.c` | LRA in closed-loop: quick calibration, single effects and a sequence | [LRA](#lra) |
| `drv2605l_calibration.c` | Calibration and diagnostics, with the values to reuse at startup | [ERM](#erm) or [LRA](#lra) |
| `drv2605l_real_time_playback.c` | Intensity driven over I2C: ramps and pulses | [ERM](#erm) |
| `drv2605l_pwm_input.c` | Intensity driven by a PWM signal on IN/TRIG | [PWM input](#pwm-input) |

## :electric_plug: Wiring
The diagrams show how the examples are wired, with a Pico board and a DRV2605L breakout board:
- **IN/TRIG**: tie it to GND when it is not used, as in the ERM and LRA diagrams.
- **EN**: it is tied to 3V3, so the device is always enabled. To control it from the microcontroller, connect it to GP28 instead (purple wire) and uncomment the `power_on(EN_PIN)` line in the example.

> [!WARNING]
> Never connect EN to both 3V3 and GP28: a GPIO driven low would short 3V3.

### ERM
![ERM wiring](docs/images/wiring-erm.svg)

### LRA
![LRA wiring](docs/images/wiring-lra.svg)

### PWM input
![PWM input wiring](docs/images/wiring-pwm.svg)

## :books: References

- [DRV2605L Datasheet](https://www.ti.com/lit/ds/symlink/drv2605l.pdf)

## :heavy_exclamation_mark: Disclaimer
This software is provided **"AS IS"**, without warranty of any kind.
The author(s) accept no responsibility for any damage to hardware, data loss, device malfunction, or any other direct or indirect consequences arising from the use or misuse of this code.

**Use at your own risk.** It is your sole responsibility to ensure that this software is appropriate and safe for your specific hardware and use case.

## :scroll: License
This project is released under the [MIT License](LICENSE).
