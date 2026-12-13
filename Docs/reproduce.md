# Reproduce the checks

[Project overview](../README.md)

Start in a disposable checkout at the repository root. Some examples regenerate tracked outputs.



Host tests use Python 3.12 and GCC or Zig 0.14.1.

```powershell
python Tests/verify.py
./Firmware/build.ps1
```

The script looks for STM32CubeIDE under `C:/ST`. Use Firmware/sense.hex for SWD programming on a compatible target.
