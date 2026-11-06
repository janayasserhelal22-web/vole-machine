#include "VoleMachine.h"
#include"HexUtils.h"


VoleMachine::VoleMachine():
memory(),registers(),screen(),cpu(memory,registers,screen),loader(memory){}



bool VoleMachine::loadProgram(const std:: string& filename, uint8_t startAddress){
    if(!loader.loadProgram(filename,startAddress))return false;
    cpu.resetForProgram(startAddress);
    screen.clear();
    return true;
}
std:: string VoleMachine:: getLoadError()const{
    return loader.getLastError();
}
ExecutionStatus VoleMachine::step(){
    return cpu.step();
}
ExecutionStatus VoleMachine::runToHalt(){
    ExecutionStatus status =ExecutionStatus::Running;
    const long MAX_STEPS=1000000;
    long count=0;
    while(status == ExecutionStatus::Running && count< MAX_STEPS){
        status= cpu.step();
        count++;
    }
    return status;
}

bool VoleMachine::isHalted()const{
    return cpu.isHalted();
}

bool VoleMachine::editMemory(uint8_t address,uint8_t value){
    if(!memory.isValidAddress(address))return false;
    memory.write(address,value);
    return true;
}
bool VoleMachine::editRegister(uint8_t index,uint8_t value){
    if(!registers.isValidIndex(index))return false;
    registers.write(index,value);
    return true;
}
bool VoleMachine::setPC(uint8_t address){
    return cpu.setPC(address);
}
std::string VoleMachine::getStateText()const{
    std::string text;
    text+="PC:"+byte_to_hex(cpu.getPC())+"\n";
    text+="IR:"+cpu.getIR().toString()+"\n\n";
    text+="Registers:\n"+registers.asString()+"\n";
    text+="Memory:\n"+memory.asMatrix()+"\n";
    text+="Screen:\n"+ screen.getOutput();
    return text;
}

