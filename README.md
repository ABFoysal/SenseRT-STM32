# SenseRT-STM32 · Sensor acquisition and supervision

A four-task monitor converts the position of a potentiometer into averaged voltage reports and checks whether each processing stage is making progress.

**STM32F103 · FreeRTOS 11.1 · Arm GNU**

![PA4 receives the filtered potentiometer voltage. PA9 transmits the reports.](Hardware/schematic.svg)

*PA4 receives the filtered potentiometer voltage. PA9 transmits the reports.*

## Results

Host tests cover all 4,096 constant ADC codes, a mixed window, counter rollover and all eight combinations of task health. The diagram shows the intended schedule.

![Nominal task cadence. The supervisor checks progress counters independently of data flow.](Images/signal-path.svg)

*Nominal task cadence. The supervisor checks progress counters independently of data flow.*

## Key specifications

| Parameter | Design basis |
|---|---|
| Acquisition | One sample per 10 ms at nominal 1 ms tick |
| Average | Ten samples, 90 ms between first and last |
| Reporting | One result per 100 ms at 115200 baud |
| Supervision | Every 250 ms, minimum 23 samples, two averages and two reports |

## Working principle

The ADC task feeds a queue. The averaging task sends a rounded millivolt result to the UART task. At 4 MHz the 252-cycle conversion takes about 63 µs. A 13-byte frame at ten bits per byte needs about 1.13 ms. The health task reloads the watchdog only if progress and fault checks pass.

## Engineering files

[Tasks](Firmware/app.c) · [Supervisor](Firmware/monitor.h) · [Kernel license](Firmware/kernel/LICENSE.md) · [BOM](Hardware/bom.csv) · [Build log](Results/build.log)

[Build configuration](Firmware/build.ps1) · [Host tests](Tests/) · [timing notes](Hardware/timing.md)

[Reproduction instructions](Docs/reproduce.md) · [Automated checks](.github/workflows/checks.yml)

## Verification and limitations

The ARM build and native tests passed. Conversion and transmission times are calculated. Actual task jitter, queue delays and watchdog resets remain unmeasured.
