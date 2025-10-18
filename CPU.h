#include <iostream>
#include <bitset>
#include <stdio.h>
#include<stdlib.h>
#include <string>
#include <map>
using namespace std;


class Instruction {
private:
    void decode(uint32_t);  // instruction decode helper function
public:
    unsigned int opcode;
    unsigned int rs1;
    unsigned int rs2;
    unsigned int rd;
    unsigned int funct3;
    unsigned int funct7;
    uint32_t instr;
    Instruction(unsigned char b0, unsigned char b1, unsigned char b2, unsigned char b3); // constructor
    char instr_type;
    
};

class CPU {
private:
    // instruction memory
	unsigned char instr_memory[4096];
    // program counter
	unsigned long PC;
    // simulates resigter profile with an array
    int registerFile[32];
    // data memory byte addressable in little endian fashion
    map<uint32_t, uint8_t> dmemory;
    
    // Control signals
    uint8_t immType;
    uint8_t ALUCtrl;
    bool registerWrite;
    bool memoryRead;
    bool memoryWrite;
    char pcWrite;
    char ALUSource;
    char RegWriteSource;
    
    // Datapath
    // stores generated immediate value
    int imm;
    // stores values of r1 and r2 within a single cycle
    int reg1, reg2;
    // stores main ALU result
    int ALUres;
    // stores memory read data
    int memData;
    // stores next PC
    unsigned long nextPC;
    // stores jump PC
    unsigned long PCres;


public:
    Instruction* instr;
	CPU(unsigned char inst_mem[]);
    ~CPU();
	unsigned long readPC();
    
	void incPC();
    
    // Controller
    void fetch();       // fetches and classifies current instruction
    void mainControl(); // interprets opcode and generate control signals
    void ALUControl();  // determines type of operation required
	
    // Datapath
    void immGen();
    void mainALU();
    void regRead();
    void regWrite();
    void memread();
    void memwrite();
    void pcALU();
    void updatePC();
    
    // get results
    int get_a0();
    int get_a1();
};

// add other functions and objects here
