# SenseRT-STM32 · FreeRTOS analog monitor

Four tasks sample an analog signal, calculate averages, report them over UART and supervise task progress.

## Hardware and software

STM32F103C8T6, FreeRTOS 11.1.0, a 10 kΩ potentiometer, Arm GNU tools and PowerShell.

## Working principle

The acquisition task samples every 10 ms. A second task averages ten readings. The reporter transmits the result and a supervisor checks all three progress counters every 250 ms.

## System design

Connect the wiper to PA4 with 100 nF to ground. Read PA9 using 3.3 V UART at 115200 8N1. The [timing notes](Hardware/timing.md) give task priorities and watchdog criteria.

## Results

Native tests cover all 4,096 constant ADC inputs, a mixed window, counter rollover and all eight combinations of task health.

![Analog input and serial wiring](Hardware/schematic.svg)

## Project files

[Tasks](Firmware/app.c) · [Supervisor](Firmware/monitor.h) · [Kernel license](Firmware/kernel/LICENSE.md) · [BOM](Hardware/bom.csv) · [Build log](Results/build.log)

## How to run

Host tests use Python 3.12 and GCC or Zig 0.14.1.

```powershell
python Tests/verify.py
./Firmware/build.ps1
```

The script looks for STM32CubeIDE under `C:/ST`. Use Firmware/sense.hex for SWD programming on a compatible target.

## Validation status and limitations

The host exercises arithmetic and health decisions. The 63 µs ADC conversion time is calculated. Actual jitter, queue delays and watchdog reset behavior need target tests.

[Automated checks](.github/workflows/checks.yml) · [Tests](Tests/)
