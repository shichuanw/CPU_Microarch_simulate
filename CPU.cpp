#include "CPU.h"

// -- implementation of CPU simulation --
CPU::CPU(unsigned char instrMem[])
{
	PC = 0; //set PC to 0
    registerFile[0] = 0;    // sets x0 = 0
	for (int i = 0; i < 4096; i++) //copy instrMEM
	{
		dmemory[i] = instrMem[i];
	}
    instr = nullptr;
}

CPU::~CPU() {
    delete instr;
}


unsigned long CPU::readPC()
{
	return PC;
}
void CPU::incPC()
{
	PC++;
}

void CPU::fetch() {
    if (instr)
        delete instr;
    unsigned long instr_addr = PC * 4;
    instr = new Instruction(dmemory[instr_addr], dmemory[instr_addr+1], dmemory[instr_addr+2], dmemory[instr_addr+3]);
    
}

void CPU::mainControl() {
    switch (instr->instr_type) {
        case 'R':
            registerWrite = true;
            memoryWrite = false;
            pcWrite = false;
            immType = 0;
            ALUSource = 'r';
            RegWriteSource = 'a';
            break;
        case 'U':
            registerWrite = true;
            memoryWrite = false;
            pcWrite = false;
            immType = 0;
            ALUSource = 'r';
            RegWriteSource = 'i';
            break;
        case 'I':
            registerWrite = true;
            memoryWrite = false;
            pcWrite = false;
            immType = 1;
            ALUSource = 'i';
            RegWriteSource = 'a';
            break;
        default:
            return;
    }
}

// ALUCtrl: add, sub, shift left, shift right, and, or, lessthan
void CPU::ALUControl(){
    switch (instr->instr_type) {
        // R type instructions: SRA, SUB, AND
        case 'R':
            switch (instr->funct3) {
                case 0: // func3 = 000: SUB
                    ALUCtrl = 1;
                    break;
                case 5: // func3 = 101: SRA
                    ALUCtrl = 3;
                    break;
                case 7: // func3 = 111: AND
                    ALUCtrl = 4;
                    break;
            }
            break;
            
        // I type instructions: ADDI, ORI, SLTIU
        case 'I':
            switch (instr->funct3) {
                case 0: // func3 = 000: ADDI
                    ALUCtrl = 0;
                    break;
                case 3: // func3 = 011: SLTIU
                    ALUCtrl = 6;
                    break;
                case 6: // func3 = 110: ORI
                    ALUCtrl = 5;
                    break;
            }
            break;
    }
}


// --- Arithmatic units ---
void CPU::immGen() {
    switch (immType) {
        case 0: // LUI only
            imm = instr->instr & 0xfffff000;
            break;
        case 1: // all I type instructions
            imm = ((int32_t)instr->instr) >> 20;
            break;
        default:
            break;
    }
    return;
}

// Operates According to ALUCtrl
void CPU::mainALU(){
    // decides operand 2 based on ALUSource
    int src;
    switch (ALUSource) {
        case 'i':
            src = imm;
            break;
        case 'r':
            src = reg2;
            break;
        default:
            src = reg2;
            break;
    }
    
    switch (ALUCtrl) {
        case 0:
            ALUres = reg1 + src;
            break;
        case 1:
            ALUres = reg1 - src;
            break;
        case 2:
            ALUres = reg1 << src;
            break;
        case 3:
            ALUres = (int32_t)reg1 >> (src & 0x1f);
            break;
        case 4:
            ALUres = reg1 & src;
            break;
        case 5:
            ALUres = reg1 | src;
            break;
        case 6:
            ALUres = ((uint32_t)reg1 < (uint32_t)src) ? 1 : 0;
            break;
        default:
            ALUres = 0;
            break;
    }
}

// --- registor read and write ---
void CPU::regRead(){
    reg1 = registerFile[instr->rs1];
    reg2 = registerFile[instr->rs2];
    return;
}

void CPU::regWrite() {
    if (!registerWrite)
        return;
    switch (RegWriteSource) {
        case 'i':
            registerFile[instr->rd] = imm;
            break;
        case 'a':
            registerFile[instr->rd] = ALUres;
            break;
        case 'm':
            registerFile[instr->rd] = memData;
            break;
        default:
            registerFile[instr->rd] = ALUres;
            break;
    }
    registerFile[0] = 0;    // ensures x0 = 0 at all times
}

// --- memory read and write ---
void CPU::memread() {
    return;
}
void CPU::memwrite(){
    return;
}

// --- getting results ---
int CPU::get_a0() {
    return registerFile[10];
}
int CPU::get_a1() {
    return registerFile[11];
}


// -- implementation of Instruction --
// initialize the instruction instance with a 32-bit instruction
Instruction::Instruction(unsigned char b0, unsigned char b1, unsigned char b2, unsigned char b3) {
    uint32_t val =
        ((uint32_t)b0) |
        ((uint32_t)b1 << 8) |
        ((uint32_t)b2 << 16) |
        ((uint32_t)b3 << 24);

    instr = val;
    decode(val);
}

// assigns values to each segment accordingly and labels instruction type
void Instruction::decode(uint32_t val) {
    opcode = val & 0x7F;                 // bits [6:0]
    rd     = (val >> 7) & 0x1F;          // bits [11:7]
    funct3 = (val >> 12) & 0x07;         // bits [14:12]
    rs1    = (val >> 15) & 0x1F;         // bits [19:15]
    rs2    = (val >> 20) & 0x1F;         // bits [24:20]
    funct7 = (val >> 25) & 0x7F;         // bits [31:25]
    switch (opcode) {
        case 0x33:
            instr_type = 'R';
            break;
        case 0x37:
            instr_type = 'U';
            break;
        case 0x13:
            instr_type = 'I';
            break;
        default:
            instr_type = 'F';
            break;
    }
}

