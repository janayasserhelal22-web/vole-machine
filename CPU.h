#ifndef CPU_H
#define CPU_H
#include"Enums.h"
#include<cstdint>
#include"Instruction.h"
#include"ALU.h"
class Memory;
class RegisterFile;
class Screen;
class CPU{
    private:
    uint8_t pc;
    Instruction  ir;
    ALU alu;
    Memory& memory;
    bool halted;
    RegisterFile&registers;
    Screen& screen;
    bool fetch();
    bool decode();
    ExecutionStatus execute();
    void execLoadMem();
    void execLoadValue();
    void execStore();
    void execMove();
    void execAddInt();
    void execAddFloat();
    void execOr();
    void execAnd();
    void execXor();
    void execRotate();
    bool execJump();
    void execHalt();

public:
CPU( Memory& memory,RegisterFile& registers,Screen & screen);
ExecutionStatus step();
void resetForProgram(uint8_t startAddress);
bool setPC(uint8_t startAddress);
uint8_t getPC() const;
Instruction getIR()const;
bool isHalted()const;
};
#endif
