#include "CPU.h"

// -- implementation of CPU simulation --
CPU::CPU(unsigned char instrMem[])
{
	PC = 0;                         // set PC to 0
    registerFile[0] = 0;            // sets x0 = 0
	for (int i = 0; i < 4096; i++)  // copy instrMEM
	{
		instr_memory[i] = instrMem[i];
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
	nextPC = PC + 4;
}

// loads new instruction into instr, which classifies the instruction
void CPU::fetch() {
    if (instr)
        delete instr;
    unsigned long instr_addr = PC;
    instr = new Instruction(instr_memory[instr_addr], instr_memory[instr_addr+1], instr_memory[instr_addr+2], instr_memory[instr_addr+3]);
    
}

// sends out control signals based on opcode
void CPU::mainControl() {
    switch (instr->instr_type) {
        case 'R':
            registerWrite = true;
            memoryRead = false;
            memoryWrite = false;
            pcWrite = 'n';
            immType = 0;
            ALUSource = 'r';
            RegWriteSource = 'a';
            break;
        case 'U':
            registerWrite = true;
            memoryRead = false;
            memoryWrite = false;
            pcWrite = 'n';
            immType = 0;
            ALUSource = 'r';
            RegWriteSource = 'i';
            break;
        case 'I':
            registerWrite = true;
            memoryRead = false;
            memoryWrite = false;
            pcWrite = 'n';
            immType = 1;
            ALUSource = 'i';
            RegWriteSource = 'a';
            break;
        case 'L':
            registerWrite = true;
            memoryRead = true;
            memoryWrite = false;
            pcWrite = 'n';
            immType = 1;
            ALUSource = 'i';
            RegWriteSource = 'm';
            break;
        case 'S':
            registerWrite = false;
            memoryRead = false;
            memoryWrite = true;
            pcWrite = 'n';
            immType = 2;
            ALUSource = 'i';
            RegWriteSource = 'a';
            break;
        case 'J':
            registerWrite = true;
            memoryRead = false;
            memoryWrite = false;
            pcWrite = 'j';
            immType = 1;
            ALUSource = 'i';
            RegWriteSource = 'p';
            break;
        case 'B':
            registerWrite = false;
            memoryRead = false;
            memoryWrite = false;
            pcWrite = 'b';
            immType = 3;
            ALUSource = 'r';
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
                case 0: // funct3 = 000: SUB
                    ALUCtrl = 1;
                    break;
                case 5: // funct3 = 101: SRA
                    ALUCtrl = 3;
                    break;
                case 7: // funct3 = 111: AND
                    ALUCtrl = 4;
                    break;
            }
            break;
            
        // I type instructions: ADDI, ORI, SLTIU
        case 'I':
            switch (instr->funct3) {
                case 0: // funct3 = 000: ADDI
                    ALUCtrl = 0;
                    break;
                case 3: // funct3 = 011: SLTIU
                    ALUCtrl = 6;
                    break;
                case 6: // funct3 = 110: ORI
                    ALUCtrl = 5;
                    break;
            }
            break;
        
        // Load and Save instructions:
        case 'L':
        case 'S':
            ALUCtrl = 0;    // add to get address
            break;
            
        // Branch and Jump instruction:
        case 'J':
            ALUCtrl = 0;    // add to get address
            break;
        case 'B':
            ALUCtrl = 1;    // sub to check if equal
            break;
    }
}


// --- Arithmatic units ---
// generates immediate value based on immtype
void CPU::immGen() {
    switch (immType) {
        case 0: // LUI only
            imm = instr->instr & 0xfffff000;
            break;
        case 1: // all I type instructions
            imm = ((int32_t)instr->instr) >> 20;
            break;
        case 2: // save instructions
            imm = (((int32_t)instr->instr) >> 25 << 5) | instr->rd;
            break;
        case 3: // Branch instructions
            imm = 0;
            imm |= ((instr->instr >> 31) & 0x1)  << 12; // imm[12]
            imm |= ((instr->instr >> 25) & 0x3F) << 5;  // imm[10:5]
            imm |= ((instr->instr >> 8)  & 0xF)  << 1;  // imm[4:1]
            imm |= ((instr->instr >> 7)  & 0x1)  << 11; // imm[11]
            if (imm & 0x1000) {
                imm |= 0xFFFFE000;
            }
            break;
    }
    return;
}

// Operates according to ALUCtrl and ALUSource
void CPU::mainALU(){
    // decides operand 2 based on ALUSource
    int src;
    switch (ALUSource) {
        case 'i':
            src = imm;
            break;
        case 'r':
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

// writes back to register if necessary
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
        case 'p':
            registerFile[instr->rd] = (uint32_t)nextPC;
            break;
        default:
            registerFile[instr->rd] = ALUres;
            break;
    }
    registerFile[0] = 0;    // ensures x0 = 0 at all times
}

// --- memory read and write ---
// reads from memory if necessary
void CPU::memread() {
    if (!memoryRead)
        return;
    switch (instr->funct3) {
        case 2: // funct3 = 010: LW
            memData = 
                (dmemory[ALUres]) |
                (dmemory[ALUres+1] << 8) |
                (dmemory[ALUres+2] << 16) |
                (dmemory[ALUres+3] << 24);
            break;
        case 4: // funct3 = 100: LBU
            memData = dmemory[ALUres];
            break;
        default:
            break;
    }
}
// writes to memory if necessary
void CPU::memwrite(){
    if (!memoryWrite)
        return;
    switch (instr->funct3) {
        case 2: // funct3 = 010: SW
            dmemory[ALUres] = reg2 & 0xff;
            dmemory[ALUres+1] = (reg2 >> 8) & 0xff;
            dmemory[ALUres+2] = (reg2 >> 16) & 0xff;
            dmemory[ALUres+3] = (reg2 >> 24) & 0xff;
            break;
        case 1: // funct3 = 001: SHW
            dmemory[ALUres] = reg2 & 0xff;
            dmemory[ALUres+1] = (reg2 >> 8) & 0xff;
            break;
        default:
            break;
    }
}

// --- Updating PC ---
// Calculates brance destination
void CPU::pcALU() {
    PCres = PC + imm;
}
// Updates PC based on pcWrite
void CPU::updatePC() {
    switch (pcWrite) {
        case 'j':
            PC = ALUres & ~1;
            break;
        case 'b':
            if (ALUres != 0) {
                cout << "Branching to " << PCres << endl;
                PC = PCres;
                break;
            }
        default:
            PC = nextPC;
            break;
    }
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
        case 0x03:
            instr_type = 'L';
            break;
        case 0x23:
            instr_type = 'S';
            break;
        case 0x67:
            instr_type = 'J';
            break;
        case 0x63:
            instr_type = 'B';
            break;
        default:
            instr_type = 'F';
            break;
    }
}

