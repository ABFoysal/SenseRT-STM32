# SenseRT-STM32
Abul Bashar Foysal · FreeRTOS V11.1.0 / Cortex-M3

Run ./build.ps1 in PowerShell using STM32CubeIDE GNU tools under C:/ST. The included subset of the [FreeRTOS kernel](https://github.com/FreeRTOS/FreeRTOS-Kernel/tree/V11.1.0) retains its license in kernel/LICENSE.md. Register access and startup derive from CoreDrive. Target STM32F103C8T6 with HSI 8 MHz, SysTick 1 ms, 12 KiB heap and four 256-word task stacks.

Use CoreBoard with a 10 kΩ potentiometer between VDD and GND. Connect the wiper to PA4, place 100 nF to ground at the input and use a 3.3 V UART receiver on PA9 with shared ground. Flash sense.hex via SWD. Log 115200 8N1.

|Task|Priority|Release and deadline assumption|
|---|---:|---|
|ADC|4|Every 10 ticks, one conversion into eight-slot FIFO|
|Mean|3|On each sample, emit rounded mean in mV every ten samples to four-slot FIFO|
|Health|2|Every 250 ticks, require 23 samples, two means and two reports|
|UART|1|On result, send PA4,dddd,mV with CRLF|

ADC clock 4 MHz and 252 conversion cycles imply about 63 µs per sample. A 13-byte line requires 1.13 ms on the wire at nominal baud. The moving input is averaged over nonoverlapping groups spanning 90 ms. Reference assumed 3300 mV. Serial output uses a priority-inheriting mutex shared with fault reporting. Queue overflow, timeout or missed ADC release latches a fault. Stack and allocation hooks halt. Only a healthy supervisor reloads the independent watchdog, nominally 2 s at 40 kHz LSI divided by 64. Timing values are estimates. No measured worst-case execution times.

Check 0, half-scale and full-scale with a reference meter. Count 100 frames per 10 s after startup. In a test build suppress the report task progress counter and verify FAULT followed by WATCHDOG after reset. Repeat under peak load and collect actual jitter before accepting real-time performance.

![Sensor wiring](schematic.svg)

## Validation evidence

[Local build log](build.log). This revision has not been tested on physical hardware.

### Watchdog coverage

Every 250 ms the supervisor takes a consistent snapshot of all three progress counters. A window needs at least 23 acquisitions, two completed ten-sample averages and two transmitted reports. The thresholds allow boundary jitter around the nominal 25 acquisitions. A queue fault, missed release or serial failure remains latched even if the rate subsequently recovers.

The native test exercises all 4096 constant ADC codes, a mixed input window, unsigned counter wrap and all eight combinations of slow stages. It does not emulate the scheduler or measure worst-case latency.

## Source checks

Install Python 3.12 or later and a host GCC toolchain or Zig 0.14.1. Run `python verify.py` in this directory. The [GitHub workflow](.github/workflows/checks.yml) runs the same host checks. Hardware verification is separate.
