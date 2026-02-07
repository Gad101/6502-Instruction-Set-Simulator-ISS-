# 6502 Instruction Set Simulator (ISS)

**CSCE 2303 - Computer Organization and Assembly Language Programming**  
**Fall 2025 - Project 1**

---

## Overview

This project implements a complete Instruction Set Architecture (ISS) simulator for the 6502 microprocessor. The simulator reads binary machine code files (.bin) and executes them instruction by instruction, emulating the behavior of real 6502 hardware.

### Key Features
- ✅ Full 6502 instruction set support (56 official instructions)
- ✅ All 13 addressing modes implemented
- ✅ System call support via BRK instruction
- ✅ Memory modification tracking
- ✅ Human-readable instruction trace output
- ✅ Clean separation of concerns architecture

---

## Build Instructions

### Prerequisites
- C++17 compatible compiler (g++, clang++)
- Make (optional)
- Git

### Compilation

#### Option 1: Using Makefile
```bash
make
```

#### Option 2: Manual Compilation
```bash
g++ -std=c++17 -o is8sim main.cpp cpu6502.cpp addressingModes.cpp \
    decoder.cpp handlers.cpp -I.
```

### Clean Build
```bash
make clean
make
```

---

## Usage Guidelines

### Basic Usage
```bash
./is8sim <machine_code_file.bin>
```

### Examples

**Run a test program:**
```bash
./is8sim tests/test_arithmetic.bin
```

**Run with redirection (save output):**
```bash
./is8sim tests/test_loops.bin > output.txt
```

### Expected Output Format

The simulator produces:
1. **Load confirmation** - Shows bytes loaded into memory
2. **Instruction trace** - Each instruction executed with address and operands
3. **System call output** - Results from putc, puts, puthex8
4. **CPU state** - Final register and flag values
5. **Modified memory** - Memory locations that were written to

**Example Output:**
```
✅ Loaded 156 bytes into memory.

========== EXECUTION START ==========

0000: LDA #$42
0002: STA $0200
0005: LDX #$00
0007: INX
0008: CPX #$0A
000A: BNE $0007
000C: BRK

[SYSCALL] Exit with code: 0

========== EXECUTION COMPLETE ==========
===== CPU STATE =====
A  = $42
X  = $0A
Y  = $00
SP = $FD
PC = $000D
SR = $34 [--B-I--]
=====================

===== MODIFIED MEMORY =====
0200: 42
===========================
```

---

## Design Overview

### Architecture

Our simulator follows a clean, modular architecture with clear separation of concerns:
```
┌─────────────────────────────────────────────────┐
│                    main.cpp                     │
│         (Command-line interface & entry)        │
└────────────────────┬────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────┐
│                  cpu6502.cpp                    │
│       (CPU state, memory, execution loop)       │
└───┬──────────────────────────┬──────────────────┘
    │                          │
    ▼                          ▼
┌──────────────┐         ┌──────────┐
│ addressing   │         │ handlers │
│ Modes.cpp    │         │   .cpp   │
│              │         │          │
│ - Opcode     │         │ - LDA    │
│   Decoder    │         │ - STA    │
│ - Addressing │         │ - ADC    │
│   Resolver   │         │ - etc... │
└──────────────┘         └──────────┘
       │                       │
       └───────────┬───────────┘
                   │
            Instruction Execution
```

### Component Responsibilities

#### **1. main.cpp**
- Command-line argument parsing
- File loading
- Execution orchestration
- Error handling

#### **2. cpu6502.cpp / cpu6502.h**
- CPU state management (A, X, Y, PC, SP, SR registers)
- 64KB memory simulation
- Fetch-decode-execute cycle
- Stack operations
- Flag management
- Modified memory tracking

#### **3. decoder.cpp / addressingModes.h**
- **OpcodeDecoder**: Pattern-based opcode decoding
  - Groups opcodes by `aaabbbcc` bit pattern
  - Determines mnemonic and addressing mode
  - Calculates instruction length
- **DecodedOpcode struct**: Decoded instruction information

#### **4. addressingModes.cpp / addressingModes.h**
- **AddressingModeResolver**: Operand resolution for all modes
- **ResolvedOperand struct**: Contains address and/or value
- Implements all 13 addressing modes:
  - Immediate, Zero Page, Zero Page X/Y
  - Absolute, Absolute X/Y
  - Indirect, Indexed Indirect, Indirect Indexed
  - Accumulator, Implied, Relative

#### **5. handlers.cpp / handlers.h**
- Instruction execution handlers (56 handlers)
- System call implementation
- Flag updates and CPU state modifications
- Clean separation: handlers focus on WHAT, not HOW

### Key Design Decisions

#### **Separation of Addressing Mode Logic**
Instead of embedding addressing mode logic in each handler, we created a centralized `AddressingModeResolver`. This:
- Eliminates code duplication (60% reduction in handler code)
- Makes handlers more readable and maintainable
- Allows independent testing of addressing modes
- Follows Single Responsibility Principle

**Before:**
```cpp
void LDA_handler(CPU6502& cpu, const Instruction& instr) {
    if (instr.mode == IMMEDIATE) {
        cpu.A = instr.operand1;
    } else if (instr.mode == ZERO_PAGE) {
        uint16_t addr = instr.operand1;
        cpu.A = cpu.readByte(addr);
    } else if (instr.mode == ABSOLUTE) {
        // ... more code
    }
    // ... 10 more modes
}
```

**After:**
```cpp
void LDA_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    cpu.A = op.value;
    cpu.updateZeroAndNegativeFlags(cpu.A);
}
```

#### **Pattern-Based Opcode Decoding**
The 6502 uses bit patterns in opcodes (`aaabbbcc`). We decode using these patterns:
- **cc (bits 0-1)**: Instruction group (01 = ALU, 10 = RMW, 00 = Control)
- **bbb (bits 2-4)**: Addressing mode within group
- **aaa (bits 5-7)**: Specific instruction within group

This approach is more efficient and maintainable than a 256-entry lookup table.

#### **Early PC Increment**
We increment the Program Counter BEFORE executing handlers. This simplifies branch logic:
```cpp
PC += instr.bytes;  // Increment first
instr.handler(*this, instr);  // Then execute
```

Branches simply overwrite PC with the target address.

---

## System Calls

The simulator supports 4 system calls via the `BRK` instruction, with the system call ID in the X register:

| ID | Name | Purpose | Inputs | Example |
|----|------|---------|--------|---------|
| 0 | exit | Stop simulator | A = exit code | `LDX #$00; LDA #$00; BRK` |
| 1 | putc | Print ASCII character | A = character | `LDX #$01; LDA #$41; BRK` → prints 'A' |
| 2 | puts | Print null-terminated string | Pointer at $00/$01 (little-endian) | See below |
| 3 | puthex8 | Print byte as 2 hex digits | A = byte to print | `LDX #$03; LDA #$FF; BRK` → prints FF |

### System Call Examples

#### Exit with code
```assembly
LDA #$00    ; Exit code 0
LDX #$00    ; Syscall 0 (exit)
BRK
```

#### Print a character
```assembly
LDA #$48    ; 'H'
LDX #$01    ; Syscall 1 (putc)
BRK
```

#### Print a string
```assembly
; Store "Hello" at 0x0300
LDA #$48 : STA $0300  ; 'H'
LDA #$65 : STA $0301  ; 'e'
LDA #$6C : STA $0302  ; 'l'
LDA #$6C : STA $0303  ; 'l'
LDA #$6F : STA $0304  ; 'o'
LDA #$00 : STA $0305  ; null terminator

; Set pointer in zero page
LDA #$00 : STA $00    ; Low byte of 0x0300
LDA #$03 : STA $01    ; High byte

; Call puts
LDX #$02    ; Syscall 2 (puts)
BRK
```

#### Print hex value
```assembly
LDA #$FF    ; Value to print
LDX #$03    ; Syscall 3 (puthex8)
BRK         ; Prints: FF
```

---

## References

### 6502 Documentation
- [6502 Instruction Set Reference](https://www.masswerk.at/6502/6502_instruction_set.html)
- [6502 Opcode Matrix](http://www.6502.org/tutorials/6502opcodes.html)
- [Online 6502 Assembler](https://www.masswerk.at/6502/assembler.html)


## Acknowledgments

- **Professor**: Mohamed Shalan for project guidance

---

**Version**: 1.0  
**Course**: CSCE 2303 - Computer Organization and Assembly Language Programming  
**Institution**: American University in Cairo (AUC)
