#include "CPU.h"

// -- implementation of CPU simulation --
CPU::CPU(unsigned char instrMem[])
{
	PC = 0; //set PC to 0
	for (int i = 0; i < 4096; i++) //copy instrMEM
	{
		dmemory[i] = instrMem[i];
	}
    current_instr = nullptr;
}

CPU::~CPU() {
    delete current_instr;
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
    if (current_instr)
        delete current_instr;
    unsigned long instr_addr = PC * 4;
    current_instr = new Instruction(dmemory[instr_addr], dmemory[instr_addr+1], dmemory[instr_addr+2], dmemory[instr_addr+3]);
    
}


// -- implementation of Instruction --
Instruction::Instruction(unsigned char b0, unsigned char b1, unsigned char b2, unsigned char b3) {
    uint32_t val =
        ((uint32_t)b0) |
        ((uint32_t)b1 << 8) |
        ((uint32_t)b2 << 16) |
        ((uint32_t)b3 << 24);

    instr = bitset<32>(val);
    decode(val);
}

void Instruction::decode(uint32_t val) {
    opcode = val & 0x7F;                 // bits [6:0]
    rd     = (val >> 7) & 0x1F;          // bits [11:7]
    funct3 = (val >> 12) & 0x07;         // bits [14:12]
    rs1    = (val >> 15) & 0x1F;         // bits [19:15]
    rs2    = (val >> 20) & 0x1F;         // bits [24:20]
    funct7 = (val >> 25) & 0x7F;         // bits [31:25]
}
