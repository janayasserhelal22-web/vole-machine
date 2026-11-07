#ifndef MENU_H
#define MENU_H

#include<string>
#include<cstdint>
#include "VoleMachine.h"
#include "Enums.h"
class Menu{
private:
VoleMachine& machine;
bool programLoaded;
bool exitRequested;
void showMenu()const;
int readChoice() const;
void handleLoad();
void handleEditMemory();
void handleEditRegister();
void handleSetPC();
void handleRun();

RunMode chooseRunMode()const;
void waitForEnter() const;
void showState()const;
bool askExitOrReload()const;
bool  readHexByte(const std::string& prompt, uint8_t& out )const;
void showStatus(ExecutionStatus status)const;

public:
explicit Menu(VoleMachine& machine);
void start();
};
#endif
