$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
$gcc=(Get-ChildItem 'C:/ST/*/*/plugins/*gnu-tools*/tools/bin/arm-none-eabi-gcc.exe' | Select-Object -First 1).FullName
$port='kernel/portable/GCC/ARM_CM3'
& $gcc -mcpu=cortex-m3 -mthumb -Os -Wall -Werror -DRTOS '-I.' -Ikernel/include "-I$port" -ffunction-sections -fdata-sections -nostartfiles '--specs=nosys.specs' '-Tmem.ld' '-Wl,--gc-sections,-Map=sense.map' startup.c io.c app.c kernel/tasks.c kernel/queue.c kernel/list.c "$port/port.c" kernel/portable/MemMang/heap_4.c -o sense.elf
if($LASTEXITCODE){throw 'build failed'}
& ($gcc.Replace('gcc.exe','objcopy.exe')) -O ihex sense.elf sense.hex
if($LASTEXITCODE){throw 'HEX failed'}
& ($gcc.Replace('gcc.exe','size.exe')) sense.elf
