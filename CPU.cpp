#include "CPU.h"
#include"Memory.h"
#include"RegisterFile.h"
#include"Screen.h"
CPU::CPU(Memory& memory,RegisterFile& registers,Screen& screen)
:pc(0),ir(Instruction::fromBytes(0,0)),
alu()
,memory(memory),
halted(false),
registers(registers),screen (screen){}
/// Set PC
void CPU::resetForProgram(uint8_t startAddress){
    pc=startAddress;
    halted=false;
    
}
bool CPU::setPC(uint8_t startAddress){
   if(startAddress%2!=0 || startAddress>= 0xFF)
    return false;

    pc=startAddress;
    return true;
    
}
//Get PC
uint8_t CPU::getPC() const {
    return pc;
}
Instruction CPU::getIR() const{
    return ir;
}
bool CPU :: isHalted()const{
    return halted;
}
//fetch
bool CPU::fetch(){
    if(static_cast<int>(pc)+1>0XFD){
        halted=true;
        return false;
    }
    uint8_t heigh=memory.read(pc);
     uint8_t low=memory.read(pc+1);
ir=Instruction::fromBytes(heigh,low);
pc+=2;
return true;
}
//Decode
bool CPU::decode(){
    return ir.isValid();
}
//execute
ExecutionStatus CPU::execute(){
    uint8_t opcode=ir.getOpcode();
    switch(opcode){
        case 0x1:
        execLoadMem();
        break;
         case 0x2:
        execLoadValue();
        break;
         
        case 0x3:
        execStore();
        break;
         case 0x4:
        execMove();
        break;
         case 0x5:
        execAddInt();
        break;
         case 0x6:
        execAddFloat();
        break;
        case 0x7:
        execOr();
        break;
         case 0x8:
        execAnd();
        break;
         case 0x9:
        execXor();
        break;
         case 0xA:
        execRotate();
        break;
         case 0xB:
        execJump();
        break;
         case 0xC:
        execHalt();
        break;
        default:
        return ExecutionStatus::Invalid_Instruction;
    }
    if(halted)return ExecutionStatus::Halted;
  return ExecutionStatus ::Running;
}

//step
ExecutionStatus CPU::step(){
    if(halted || !fetch()) return ExecutionStatus::Halted;
    if(!decode())return ExecutionStatus::Invalid_Instruction;

 return execute();

}
