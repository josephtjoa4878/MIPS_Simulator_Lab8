/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
// Please finish the following functions for lab 8.
// Lab 8 will perform the following functions:
//   1. Fetch the code stored in memory
//   2. Decode the code and prepare for the execution of the code.
//   3. Setup the execution function for CPU.

// Lab 9 will perform the following functions:
//   4. Execute the code stored in the memory and print the results.
#include "header.h"
#include "lab8header.h"
extern char *regNameTab[N_REG];
unsigned int PCRegister = 0; // PC register, always pointing to the next instruction.

void CPU(char *mem){
    unsigned int machineCode = 0;
    unsigned char opcode = 0;

    // Start execution at the beginning of the code section
    PCRegister = CODESECTION;

    do {
        printf("\nPC: 0x%04x\n", PCRegister);

        //  Fetch the 32-bit instruction from memory
        machineCode = CPU_fetchCode(mem, PCRegister);

        // MIPS.asm ends with machine code 0 (or syscall/END logic)
        if (machineCode == 0)
            break;

        //  Update PC to point to the next instruction (4 bytes away)
        PCRegister += 4;

        //Decode the instruction to find the Opcode or Function code
        opcode = CPU_Decode(machineCode);
        printf("Decoded Opcode/Funct is: %02X\n", opcode);



    } while (1);

    //Display results as required
    printRegisterFiles();
    printDataMemoryDump(mem);
}

// Lab 8 - Step 1. Finish the CPU_fectchCode function to
//         read the code section from memory and
//         get the 32-bit machine code from the memory.
unsigned int CPU_fetchCode(char *mem, int codeOffset){
    unsigned int machineCode = 0;

    // We pull 4 bytes and shift them into a single 32-bit unsigned integer.
    // Using bitwise OR (|) to combine them.
    machineCode = (unsigned char)mem[codeOffset] |
                  (unsigned char)mem[codeOffset + 1] << 8 |
                  (unsigned char)mem[codeOffset + 2] << 16 |
                  (unsigned char)mem[codeOffset + 3] << 24;

    return machineCode;
}
// Lab 8 - Step 2. Finish the CPU_Decode function to
//         decode the instruction and return the
//         opcode/function of the instruction.
//         Hints: Need to consider how to find the opcode/function from different types of instructions:
//                i.e., I-, J- and R-type instructions.
//                The return value should be a 6-bit bianry code.
unsigned char CPU_Decode(unsigned int machineCode){
    // Opcode is always the most significant 6 bits [cite: 22]
    unsigned char opcode = (machineCode >> 26) & 0x3F;

    // R-type instructions have an opcode of 0.
    // If so, the operation is defined by the 'function' field (last 6 bits).
    if (opcode == 0){
        return (unsigned char)(machineCode & 0x3F);
    }

    return opcode;
}
// Lab 9: Finish the function CPU_Execution to run all the instructions.
void CPU_Execution(unsigned char opcode, unsigned int machineCode, char *mem){
    unsigned char rt = 0;
    switch (opcode)  // execute different functions when opcode is set differently.
    {
		// This is an example how lab will be executed. Please follow this example and finish exections of the code.
		// Hint: you need to implement the following instructions here:
		//       la, add, lb, bge, lw, sw, addi, j
        case 0b101111:   //"la" instruction.
            // assign the address rt = immediate address stored in machineCode;
            // first find the rt index in the register array.
            rt = (machineCode & 0x001F0000) >> 16;
            // assign the address stored in immediate field to regFile[rt];
            regFile[rt] = machineCode & 0x0000FFFF;  // get the last 16 bit as address.
            // update PCregister ???? Pay special attention to branch instructions.
            //PCRegister += 4;
            if (DEBUG_CODE){   // print the hints to the user in DEBUG_MODE
                printf("Code Executed: %08X\n", machineCode);
                printf("****** PC Register is %08X ******\n", PCRegister);
            }
            break;
        case 0b100000://"lb" instruction.
		    //....
			break;

        // continue to all the other cases used in the program.
        // case ......:


        // Should never go to default part when complete. Otherwise, that is a mistake.
        default:
            printf("Wrong instruction! You need to fix this instruction %02X %08X\n", opcode,  machineCode);
            system("PAUSE");
            exit(3);  // exit the program if running here.
            break;
    }
}
// Lab 8 - Step 3. Print all the 32 registers in regFile and names saved in
//         regNameTab. For example, it should print
//         $zero = 0x00000000
//         $at  = ... ... etc.
void printRegisterFiles(){
    printf("\n--- MIPS Register File Contents ---\n");
    for (int i = 0; i < 32; i++){
        // Display register name and its hex value
        printf("%-6s = 0x%08X", regNameTab[i], regFile[i]);

        // Formatting: 4 registers per row for readability
        if ((i + 1) % 4 == 0) printf("\n");
        else printf("\t");
    }
}

 // Lab 8 - Step 4. Call function memory_dump and pass the proper parameters to dump the first 256
//          bytes from Data section.
void printDataMemoryDump(char *mem){
    printf("\n--- Memory Dump: Data Section (256 Bytes) ---\n");
    // DATASECTION is defined as 0x2000 in header.h
    memory_dump(mem, DATASECTION, 256);
}
