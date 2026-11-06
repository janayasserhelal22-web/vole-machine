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
   if(startAddress%2!=0 || startAddress>= 0xFC)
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
       if( ! execJump()) return ExecutionStatus::Invalid_Address;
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
//INSTRUCTIONS 


//Instruction 1 _ Load from Memory
void CPU::execLoadMem() {
    uint8_t r = ir.getR();
    uint8_t xy = ir.getXY();

    uint8_t value = memory.read(xy);

    registers.write(r, value);
}

//Instruction 2 _ Load Immediate
void CPU::execLoadValue() {
    uint8_t r = ir.getR();
    uint8_t value = ir.getXY();

    registers.write(r, value);
}

//Instruction 3 _ Store (whatever it is stored in memory "30XY" or desplayed on the screen "30FF")
void CPU::execStore() {
    uint8_t r = ir.getR();
    uint8_t xy = ir.getXY();

    uint8_t value = registers.read(r);

    if (xy == 0xFF) {
        screen.display(value);
    }
    else {
        memory.write(xy, value);
    }
}




void CPU::execMove(){
    uint8_t s=registers.read(ir.getS());
    uint8_t t=ir.getT();
    registers.write( t,s);
}
//5RST s+tinto r
void CPU::execAddInt(){
   uint8_t x=registers.read(ir.getS());
   uint8_t y= registers.read(ir.getT());
   int r=ir.getR();
   uint8_t sum = alu.addTwosComplement(x,y);
   registers.write(r,sum) ;

}
//6RST  
void CPU::execAddFloat(){
    uint8_t s=registers.read(ir.getS());
    uint8_t t= registers.read(ir.getT());
    uint8_t r=ir.getR();
    uint8_t result=alu.addFloat(s,t);
    registers.write(r,result);

}
//BRXY r=r0 xy

bool CPU::execJump(){
  
    if(registers.read(ir.getR())==registers.read(0)){
       return setPC(ir.getXY());
    }
   return true;
}
//c000

void CPU::execHalt(){
    halted=true;
}

void CPU::execOr() {
    uint8_t s = registers.read(ir.getS());
    uint8_t t = registers.read(ir.getT());
    registers.write(ir.getR(), alu.bitOR(s, t));
}

void CPU::execAnd() {
    uint8_t s = registers.read(ir.getS());
    uint8_t t = registers.read(ir.getT());
    registers.write(ir.getR(), alu.bitAnd(s, t));
}

void CPU::execXor() {
    uint8_t s = registers.read(ir.getS());
    uint8_t t = registers.read(ir.getT());
    registers.write(ir.getR(), alu.bitXor(s, t));
}

//Instruction A _ Rotate Right
void CPU::execRotate() {
    uint8_t r = ir.getR();
    uint8_t count = ir.getT();
    
    uint8_t value = registers.read(r);
    uint8_t result = alu.rotateRight(value, count);

    registers.write(r, result);
}
