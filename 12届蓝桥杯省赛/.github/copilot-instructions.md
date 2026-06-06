# AI Coding Agent Instructions for 蓝桥杯省赛项目

## Project Overview
This is an **embedded systems competition project** (蓝桥杯) targeting the **STC15F2K60S2 microcontroller**. The system implements a temperature monitoring and control interface with LED display, keypad input, and sensor communication (DS18B20 temperature sensor, I2C EEPROM).

**Build System:** Keil µVision 4 (uses `project.uvproj` file)  
**Microcontroller:** STC15F2K60S2 (8051-compatible, 12MHz clock)

---

## Architecture & Component Boundaries

### Modular Structure
The codebase uses a **driver-based module architecture** with each hardware component having a dedicated `.c/.h` pair:

- **Init.c/h:** Microcontroller pin initialization, I/O port setup via P2 control lines
- **Led.c/h:** 8-bit LED array control via P0 (data) and P2 (strobe/control lines)
- **Seg.c/h:** 7-segment display multiplexing (8-digit display) using `come[]` lookup table for digit encoding
- **Key.c/h:** Keypad scanning and debouncing (4x2 matrix, ~20ms debounce window)
- **Time.c/h:** Timer0 interrupt configuration (1ms interval @12MHz, 12T mode)
- **onewire.c/h:** Single-wire protocol driver for DS18B20 temperature sensor (P1^4)
- **iic.c/h:** I2C protocol implementation on P2^0 (SCL), P2^1 (SDA)

### Application Layer
**main.c** implements three operational modes controlled by global state variables:
1. **Mode 1:** Temperature display (real-time DS18B20 reading)
2. **Mode 2:** Parameter adjustment (P_Mode: setpoint 0-99, controls DAC output)
3. **Mode 3:** DAC operation mode (alternative display)

**Key Control Flow:**
- Key debounce in `Key_Proc()` → Mode switching and parameter adjustment
- `Seg_Proc()` → Polls temperature, formats display buffer every 20ms
- `Led_Proc()` → Updates 8-bit LED state based on mode and DAC_Mode flag

---

## Critical Developer Workflows

### Building
```
Keil µVision Build (automated):
  Right-click project.uvproj → Build
  
Alternative (CLI via Uv4Caller):
  Uv4Caller.exe -o uv4.log --prjPath project.uvproj --targetName "12届蓝桥杯省赛" -c build
```

**Build Output Locations:**
- Listings: `./Listings/` (`.lst` assembly/listing files)
- Objects: `./Objects/` (compiled object files, `.m51` build project)
- Executable: `./Objects/project` (target binary)

### Debugging & Testing
- Use Keil debugger with STC15 debug pod or on-chip debugging
- Monitor serial output if UART is configured (not visible in provided code)
- Verify port operations via P0/P1/P2 register states

---

## Hardware Port Mapping & Conventions

**P0 (Port 0):** Output latch
- LED array data (8-bit): `ucled[0..7]` → bit positions 0-7
- 7-segment digit encoding via `come[]` lookup table
- Always follows P2 strobe sequence

**P2 (Port 2):** Control lines (bits 0-1 for I2C, bits 5-7 for strobes)
```c
// Standard P2 strobe pattern (used in Led_Rst, Seg_Loop, Init):
temp = P2 & 0x1f;      // Clear control bits
temp = temp | CONTROL; // Set new control value
P2 = temp;             // Pulse strobe
temp = P2 & 0x1f;      // Clear strobes
P2 = temp;
```

**P1^4:** DS18B20 one-wire data line (`sbit DQ = P1^4;`)  
**P2^0, P2^1:** I2C clock (SCL) and data (SDA)

---

## Key Code Patterns

### 1. Display Buffer Management
```c
// Seg_Buf format: [mode_indicator, spare, spare, spare, digit1, digit2, digit3, digit4]
// com[] lookup table maps display values (0-9) to 7-segment codes (0x3f-0x6f)
Seg_Buf[0] = 11;  // Mode 1 indicator
Seg_Buf[4] = (unsigned char)T / 10;  // tens digit
Seg_Buf[5] = (unsigned char)T % 10 + ',';  // ones + decimal point
```

### 2. State Machine (Mode Switching)
```c
switch(Mode) {
  case 1: // Temperature display
  case 2: // Parameter adjustment (P_Mode 0-99)
  case 3: // DAC mode
}
// Increment via Key_Down==4: Mode++, wraps 1→4→1
```

### 3. Debounce Pattern
Buttons use a `Key_Down` counter threshold of 4 (indicates stable press). Scanning interval ~10-20ms driven by timer interrupt.

### 4. Temperature Sensor Workflow
```c
T = rd_Ds18c20();  // Blocking read with init_ds18b20() reset + Write_DS18B20(0xcc/0x44)
// DS18B20 returns float, displayed with 0.01°C precision (2 decimal places)
```

---

## Development Conventions

### Variable Naming
- Global arrays: `ucled[]`, `Seg_Buf[]`, `come[]` (legacy embedded C style)
- Control flags: `DAC_Mode` (bit), `Mode` (unsigned char state)
- Temporary locals: `temp` (for P2 bit manipulation), `dat`, `i` (loop counter)

### File Organization
- `.h` files contain function prototypes and sbit declarations (e.g., `sbit DQ`, `sbit sda/scl`)
- `.c` files include STC15 chip header: `#include <STC15F2K60S2.H>`
- No comments in header guards (legacy style)

### Timing Constants
- Timer0: `TL0=0x18, TH0=0xFC` (1ms overflow @12MHz, 12T mode)
- Delay functions use loop-based timing (12MHz ÷ 12 = 1µs per NOP)
- I2C `DELAY_TIME = 5` (controls SCL/SDA timing)
- Segment/Key debounce threshold: 20ms

---

## Integration Points & External Dependencies

1. **Sensor Input:** DS18B20 one-wire → `rd_Ds18c20()` returns `float` for display
2. **User Input:** Keypad matrix scanning → `Key_Rst()` detects key presses
3. **Output:** LED array + 7-segment display → multiplexed via P0/P2 strobes
4. **Optional I2C:** EEPROM communication initialized but usage context unclear in main.c (likely for parameter storage)

**No external libraries used** — pure driver code with compiler-specific features (`sbit`, `_nop_()`) for STC15.

---

## When Making Changes

- **Adding modes:** Update `Mode` range check in `Key_Proc()` and new `case` in `Seg_Proc()` + `Led_Proc()`
- **Sensor changes:** Modify `T = rd_Ds18c20()` call site and `Seg_Buf` formatting logic
- **Display updates:** Edit `come[]` lookup table values or `Seg_Buf` assignment sequence
- **Hardware port reassignment:** Search and update `sbit` declarations and P2 bit manipulation patterns
- **Timing adjustments:** Change timer reload values (`TL0`, `TH0`) or delay loop constants — verify with oscilloscope at 12MHz

---

## Useful References
- STC15F2K60S2 datasheet: 8051-compatible, on-chip peripheral details
- Keil µVision project structure: Right-click project → Options for build settings
- One-wire protocol: DS18B20 timing requires precise microsecond-level delays
