#include "CPU.h"

#include <iostream>
#include <bitset>
#include <stdio.h>
#include<stdlib.h>
#include <string>
#include<fstream>
#include <sstream>
using namespace std;

/*
Add all the required standard and developed libraries here
*/

/*
Put/Define any helper function/definitions you need here
*/
// converts the ascii chars in instMem to binary value
unsigned char hexToVal(char c) {
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'A' && c <= 'F') 
        return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') 
        return c - 'a' + 10;
    return 0;
}

int main(int argc, char* argv[])
{
	/* This is the front end of your project.
	You need to first read the instructions that are stored in a file and load them into an instruction memory.
	*/

	/* Each cell should store 1 byte. You can define the memory either dynamically, or define it as a fixed size with size 4KB (i.e., 4096 lines). Each instruction is 32 bits (i.e., 4 lines, saved in little-endian mode).
	Each line in the input file is stored as an hex and is 1 byte (each four lines are one instruction). You need to read the file line by line and store it into the memory. You may need a mechanism to convert these values to bits so that you can read opcodes, operands, etc.
	*/

	unsigned char instMem[4096];


	if (argc < 2) {
		//cout << "No file name entered. Exiting...";
		return -1;
	}

	ifstream infile(argv[1]); //open the file
	if (!(infile.is_open() && infile.good())) {
		cout<<"error opening file\n";
		return 0; 
	}
	string line; 
	int i = 0;
	while (infile) {
        infile>>line;
        int hi = hexToVal(line[0]);
        int lo = hexToVal(line[1]);
        instMem[i] = static_cast<unsigned char>((hi << 4) | lo); // each cell represents a byte
        //cout<<instMem[i]<<endl;
        i++;
		}
	int maxPC = i; 
    
//    for (unsigned int i:instMem) {
//        cout << i << " ";
//    }

	/* Instantiate your CPU object here.  CPU class is the main class in this project that defines different components of the processor.
	CPU class also has different functions for each stage (e.g., fetching an instruction, decoding, etc.).
	*/

	CPU myCPU(instMem);  // call the approriate constructor here to initialize the processor...
	// make sure to create a variable for PC and resets it to zero (e.g., unsigned int PC = 0);

	/* OPTIONAL: Instantiate your Instruction object here. */
//	Instruction myInst(instMem[0], instMem[1], instMem[2], instMem[3]);
//    cout << myInst.instr << endl;
	
	bool done = true;
	while (done == true) // processor's main loop. Each iteration is equal to one clock cycle.  
	{
		//fetch and classify
        myCPU.fetch();
        cout << bitset<32>(myCPU.instr->instr) << " " << myCPU.instr->instr_type << endl;

		// decode and control
        myCPU.incPC();
        myCPU.mainControl();
        myCPU.ALUControl();
        myCPU.immGen();
        myCPU.regRead();
        myCPU.mainALU();
        myCPU.memread();
        myCPU.memwrite();
        myCPU.regWrite();
		
		// update PC
        myCPU.pcALU();
        myCPU.updatePC();
		if (myCPU.readPC() > maxPC)
			break;
	}
	int a0 = myCPU.get_a0();
	int a1 = myCPU.get_a1();
	// print the results (you should replace a0 and a1 with your own variables that point to a0 and a1)
	  cout << "(" << a0 << "," << a1 << ")" << endl;
	
	return 0;

}
