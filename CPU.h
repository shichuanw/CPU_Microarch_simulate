#include <iostream>
#include <bitset>
#include <stdio.h>
#include<stdlib.h>
#include <string>
using namespace std;


class Instruction { // optional
private:
    void decode(uint32_t);
    unsigned int opcode;
    unsigned int rs1;
    unsigned int rs2;
    unsigned int rd;
    unsigned int funct3;
    unsigned int funct7;
public:
    bitset<32> instr;//instruction
    Instruction(unsigned char b0, unsigned char b1, unsigned char b2, unsigned char b3); // constructor
};

class CPU {
private:
	unsigned char dmemory[4096]; //data memory byte addressable in little endian fashion;
	unsigned long PC; //pc

public:
    Instruction* current_instr;
	CPU(unsigned char inst_mem[]);
    ~CPU();
	unsigned long readPC();
	void incPC();
    
    void fetch();
	
};

// add other functions and objects here
