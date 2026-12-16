# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project

A line-following robot (school project): ESP32-S3-WROOM-1 N16R8, DRV8833 dual H-bridge, two GA12-N20 motors, QTR-8A analog line sensor. Documentation, identifiers, comments and user-facing messages are in Dutch.

Folder and file names are lowercase (`readme.md`, `technische tekeningen/`). GitHub is case-sensitive and Windows is not, so links must match the exact case.

## Commands

Every folder with a `platformio.ini` is a standalone PlatformIO project: `code/finaal`, `code/basis` and each `code/proof of concepts/*`.

```
pio run -d code/finaal                      # build
pio run -d code/finaal -t upload            # flash over USB (close the serial monitor first)
pio device monitor -b 115200                # serial monitor
```

`pio` may not be on PATH; on Windows it is at `~/.platformio/penv/Scripts/pio.exe`. There are no automated tests or linters; compile every project you touched.

The platform is pinned to `espressif32 @ ~6.13.0` (Arduino core 2.0.x). Core 3.x changes the `ledcSetup`/`ledcAttachPin` API used here.

## Architecture

- `code/proof of concepts/*`: one isolated feature each, with `schema.svg`, code and readme. They use the final robot's wiring so they double as hardware checks and must run on it unmodified.
- `code/basis`: template combining SerialCommands parameters, EEPROM, interrupt start/stop and BLE.
- `code/finaal`: the robot firmware.

`Communicatie` and `Drukknop` are deliberately duplicated in `basis` and `finaal` so each project stays self-contained; apply fixes to both.

Final firmware, where several files interact:
- `Robot` is the state machine (standstill, calibrate, drive, test, fault). The START button and text commands both go through `Robot::knop/start/stop/kalibreer`. `Robot::ga()` is the only place that changes state, and it also wakes or sleeps the motor driver and sets the LEDs.
- Everything is non-blocking from `loop()`. The PID runs every `loop` ms in `Robot::regel()`; sensor debug output is only printed at standstill so it cannot delay control.
- `pos` runs from -3.5 (line left) to +3.5 (line right). Positive correction speeds up the left wheel, turning the robot right.
- Runtime-tunable values live in `instellingen`, described by the `PARAMETERS` table (name, default from `config.h`, range). To add one: extend the struct, the table and `AANTAL_PARAMETERS`, and change `GELDIG` so old saved data is rejected. Saved values override `config.h` defaults until `defaults` + `save`.
- `BleStream` exposes the Nordic UART Service as an Arduino `Stream`, so SerialCommands handles USB and BLE alike. `Invoer` normalises case and line endings. Print user-facing text through `uit`, which writes to both. SerialCommands links command objects together, so each connection needs its own set.
- `HARDWARE_TEST` in `config.h` replaces driving with a motor test sequence.

When a command, parameter, default or pin changes, also update `gebruiksaanwijzing/readme.md` and `instructable/readme.md`.

## Hardware constraints

Pins are defined in `code/finaal/include/config.h` and follow `technische tekeningen/elektronisch/LineFollower Elektrisch.pdf`. `easyeda_linefollower_planB.json` is a different design (Arduino Pro Micro), not this robot.

- GPIO45 (START) and GPIO46 (Fault LED) are strapping pins: never add an external pull-up.
- Sensors on GPIO15-18 use ADC2, which is unreliable while Wi-Fi is active.
- The ESP32-S3 has BLE only, no classic Bluetooth (no SPP/COM port).
- nSLEEP (GPIO42) must be high to drive; the DRV8833 needs up to 1 ms to wake. nFAULT (GPIO1) is open-drain, active low.
