#include "addressingModes.h"
#include "cpu6502.h"

// ADDRESSING MODE RESOLVER IMPLEMENTATION

AddressingModeResolver::ResolvedOperand
AddressingModeResolver::resolve(CPU6502& cpu, const Instruction& instr) {
    switch (instr.mode) {
        case IMMEDIATE:
            return resolveImmediate(cpu, instr);
        case ZERO_PAGE:
            return resolveZeroPage(cpu, instr);
        case ZERO_PAGE_X:
            return resolveZeroPageX(cpu, instr);
        case ZERO_PAGE_Y:
            return resolveZeroPageY(cpu, instr);
        case ABSOLUTE:
            return resolveAbsolute(cpu, instr);
        case ABSOLUTE_X:
            return resolveAbsoluteX(cpu, instr);
        case ABSOLUTE_Y:
            return resolveAbsoluteY(cpu, instr);
        case INDIRECT:
            return resolveIndirect(cpu, instr);
        case INDEXED_INDIRECT:
            return resolveIndexedIndirect(cpu, instr);
        case INDIRECT_INDEXED:
            return resolveIndirectIndexed(cpu, instr);
        case ACCUMULATOR:
            return resolveAccumulator(cpu, instr);
        case IMPLIED:
            return resolveImplied(cpu, instr);
        case RELATIVE:
            return resolveRelative(cpu, instr);
        default:
            return {0, 0, false, false};
    }
}

AddressingModeResolver::ResolvedOperand
AddressingModeResolver::resolveImmediate(CPU6502& cpu, const Instruction& instr) {
    return {0, instr.operand1, false, true};
}

AddressingModeResolver::ResolvedOperand
AddressingModeResolver::resolveZeroPage(CPU6502& cpu, const Instruction& instr) {
    uint16_t addr = instr.operand1;
    return {addr, cpu.readByte(addr), true, true};
}

AddressingModeResolver::ResolvedOperand
AddressingModeResolver::resolveZeroPageX(CPU6502& cpu, const Instruction& instr) {
    uint16_t addr = (instr.operand1 + cpu.X) & 0xFF;
    return {addr, cpu.readByte(addr), true, true};
}

AddressingModeResolver::ResolvedOperand
AddressingModeResolver::resolveZeroPageY(CPU6502& cpu, const Instruction& instr) {
    uint16_t addr = (instr.operand1 + cpu.Y) & 0xFF;
    return {addr, cpu.readByte(addr), true, true};
}

AddressingModeResolver::ResolvedOperand
AddressingModeResolver::resolveAbsolute(CPU6502& cpu, const Instruction& instr) {
    uint16_t addr = instr.operand1 | (instr.operand2 << 8);
    return {addr, cpu.readByte(addr), true, true};
}

AddressingModeResolver::ResolvedOperand
AddressingModeResolver::resolveAbsoluteX(CPU6502& cpu, const Instruction& instr) {
    uint16_t addr = (instr.operand1 | (instr.operand2 << 8)) + cpu.X;
    return {addr, cpu.readByte(addr), true, true};
}

AddressingModeResolver::ResolvedOperand
AddressingModeResolver::resolveAbsoluteY(CPU6502& cpu, const Instruction& instr) {
    uint16_t addr = (instr.operand1 | (instr.operand2 << 8)) + cpu.Y;
    return {addr, cpu.readByte(addr), true, true};
}

AddressingModeResolver::ResolvedOperand
AddressingModeResolver::resolveIndirect(CPU6502& cpu, const Instruction& instr) {
    uint16_t ptrAddr = instr.operand1 | (instr.operand2 << 8);
    uint16_t addr = cpu.readWord(ptrAddr);
    return {addr, 0, true, false};
}

AddressingModeResolver::ResolvedOperand
AddressingModeResolver::resolveIndexedIndirect(CPU6502& cpu, const Instruction& instr) {
    uint8_t zpAddr = (instr.operand1 + cpu.X) & 0xFF;
    uint16_t addr = cpu.readByte(zpAddr) | (cpu.readByte((zpAddr + 1) & 0xFF) << 8);
    return {addr, cpu.readByte(addr), true, true};
}

AddressingModeResolver::ResolvedOperand
AddressingModeResolver::resolveIndirectIndexed(CPU6502& cpu, const Instruction& instr) {
    uint16_t baseAddr = cpu.readByte(instr.operand1) |
                        (cpu.readByte((instr.operand1 + 1) & 0xFF) << 8);
    uint16_t addr = baseAddr + cpu.Y;
    return {addr, cpu.readByte(addr), true, true};
}

AddressingModeResolver::ResolvedOperand
AddressingModeResolver::resolveAccumulator(CPU6502& cpu, const Instruction& instr) {
    return {0, cpu.A, false, true};
}

AddressingModeResolver::ResolvedOperand
AddressingModeResolver::resolveImplied(CPU6502& cpu, const Instruction& instr) {
    return {0, 0, false, false};
}

AddressingModeResolver::ResolvedOperand
AddressingModeResolver::resolveRelative(CPU6502& cpu, const Instruction& instr) {
    int8_t offset = static_cast<int8_t>(instr.operand1);
    uint16_t addr = instr.instructionPC + instr.bytes + offset;
    return {addr, 0, true, false};
}