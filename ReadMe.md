# Cubo Zucco

A C++ program that runs on a PC and drives an 8×8×8 LED cube through an ST microcontroller. The PC side builds up frames of the cube in memory and streams them over a serial (COM) connection using a small custom protocol; the microcontroller is responsible for actually lighting the LEDs.

## Architecture

```
include/
├── cube.h              # 3D LED state (the "frame buffer")
├── protocol_handler.h  # serial protocol to talk to the microcontroller
└── effect.h             # animations built on top of Cube + Protocol_handler

src/
├── cube.cpp
├── protocol_handler.cpp
├── effect.cpp
└── main.cpp              # entry point (currently empty — see Status below)
```

### `Cube`

Holds the current state of the cube as a `uint8_t leds[8][8][8]` array — one byte per LED, used as a brightness/intensity value (effects in this project use `10` for "on" and `0` for "off"). Exposes getters/setters for individual LEDs, bulk read/write of the whole array, filling one horizontal (`y`) plane at once, and clearing everything.

### `Protocol_handler`

Talks to the microcontroller over a serial port using the Windows API (`CreateFile`, `WriteFile`, `ReadFile`), at 115200 baud. It defines a tiny command protocol:

| Command | Byte   | Meaning |
|---------|--------|---------|
| `SNC`   | `0xD3` | Request to send a new cube frame |
| `ATX`   | `0xD8` | Activate / display the last sent frame |
| `CLR`   | `0xC3` | Clear the cube |
| `CID`   | `0x80` | Base offset added to a frame/cube ID |

And the microcontroller answers with one of:

| Answer | Byte   | Meaning |
|--------|--------|---------|
| `ACK`  | `0x41` | Frame received successfully |
| `NAK`  | `0x4E` | Negative acknowledgement |
| `MND`  | `0x4D` | Ready to receive the frame data |
| `NID`  | `0x49` | Invalid/unknown ID |
| `TOUT` | `0x44` | Timeout |

`send_cube()` implements the handshake: it sends `SNC`, waits for `MND` before it's allowed to stream the 512-byte cube buffer, then waits for `ACK` to confirm the microcontroller received it. `activate_cube()` tells the microcontroller to display the last-sent frame, and `clear_cube()` sends the clear command.

### `Effects`

Builds animations on top of a `Cube` and a `Protocol_handler`. It holds a raw pointer to the cube's underlying `uint8_t[8][8][8]` array so it can manipulate LEDs directly, then calls `send_cube()` + `activate_cube()` after each frame to push it to the hardware, with `sleep_for()` used to pace the animation. Effects implemented so far:

- **`meteors()`** — shifts every lit LED diagonally (down in `y`, up in `x`) each tick and spawns 1–2 new "meteors" at random edge positions, giving a falling-streak effect.
- **`random_leds()`** — fades out lit LEDs by decrementing their value each tick, and randomly lights up a few new LEDs.
- **`fill_with_planes()`** — drops a lit horizontal (`y`) plane from the top of the cube to the bottom, clearing the plane above it as it falls. Each pass stops one row higher than the last, so the layer it leaves behind stays lit — the cube fills up from bottom to top, one falling square at a time. Once full, it flashes the fully-lit cube on and off a few times.
- **`cross_fill_up()`** — lights a 2×2×2 cube at the center and expands it outward along each axis until it reaches the cube's edges, then flashes the full cube on and off.

## Protocol summary (what actually gets sent)

1. PC sends `SNC` + `cid` (the frame ID, offset by `CID`).
2. Microcontroller replies `MND` when it's ready.
3. PC streams the raw 512-byte `uint8_t[8][8][8]` buffer.
4. Microcontroller replies `ACK` once it has the full frame.
5. PC sends `ATX` + `cid` to tell the microcontroller to actually display that frame.

## Status

This is a work in progress:

- **`main.cpp` is currently empty** — there's no entry point wiring `Cube`, `Protocol_handler` and `Effects` together yet, so the project doesn't produce a runnable program as-is.
- **Windows-only.** `protocol_handler.h/.cpp` use the Win32 API directly (`windows.h`, `HANDLE`, `CreateFile`) for serial communication, so it won't build on Linux/macOS without porting that part (e.g. to `termios`).
- **No build system checked in** — no `CMakeLists.txt`, Makefile, or `.vcxproj`. To compile manually with MinGW/g++ on Windows, once `main.cpp` has an entry point:
  ```bash
  g++ -std=c++17 -Iinclude src/*.cpp -o cubo_zucco.exe
  ```
- **Serial port isn't configured yet** — `Protocol_handler::port` (e.g. `"COM3"`) is never set anywhere in the code, so `open()` will fail until that's wired up (hardcoded, read from args, etc.).

### Known issues to watch for

- In `effect.h`, the random distributions `dist_pos` are defined as `uniform_int_distribution<>(0, 8)`, which can produce `8` — out of bounds for an array indexed `0`–`7`.
- `cross_fill_up()`'s last loop (`for(int i = 0; i < 3; i++){ for(int x = 2 - i; x < 5 + i; i++){ ... } }`) increments `i` instead of `x` in the inner loop, which will loop forever instead of iterating over `x`.