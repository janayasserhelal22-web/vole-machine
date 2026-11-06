#ifndef VOLEMACHINE_H
#define VOLEMACHINE_H

#include <string>
#include <cstdint>
#include"Memory.h"
#include"RegisterFile.h"
#include "Screen.h"
#include"CPU.h"
#include"ProgramLoader.h"
#include"Enums.h"
class VoleMachine
{
private:
   Memory memory;
   RegisterFile registers;
   Screen screen;
   CPU cpu;
   ProgramLoader loader;

public:
  VoleMachine();
  VoleMachine(const VoleMachine &)=delete;
  VoleMachine& operator=(const VoleMachine&)=delete;
  bool loadProgram(const std::string& filename,uint8_t startAddress );
  std::string getLoadError() const;

   ExecutionStatus step();
   ExecutionStatus runToHalt();
   bool isHalted()const;

   bool editMemory(uint8_t address, uint8_t value);
   bool editRegister(uint8_t index, uint8_t value);
   bool setPC(uint8_t address);
   std::string getStateText()const;
};
#endif