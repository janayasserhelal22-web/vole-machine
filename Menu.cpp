#include"Menu.h"
#include"HexUtils.h"
#include<iostream>
#include<string>
using namespace std;
Menu::Menu(VoleMachine & machine)
    :machine(machine),programLoaded(false),exitRequested(false){}
void Menu::start(){
    while(!exitRequested){
        showMenu();
        int choice=readChoice();
        switch (choice){
        case 1:
        handleLoad();
        break;
        case 2:
        handleEditMemory();
        break;
         case 3:
        handleEditRegister();
        break;
        case 4:
        handleSetPC();
        break;
        case 5:
        handleRun();
        break;
        case 6:
        showState();
        break;
        case 0:
        exitRequested=true;
        break;
       default:
       cout<<"inValid choice,try again.\n";
    }
 }
 cout<<"GoodBye.\n";
}
 void Menu::showMenu()const{
    cout<<"\nVole Machine Simulator\n";
        cout<<"1.Load program from file\n";
        cout<<"2.Edit memory cell\n";
        cout<<"3.Edit register \n";
       cout<<"4.Set program counter\n";
       cout<<"5.Run Program\n";
       cout<<"6.show machine state \n";
       cout<<"0.Exit\n";
       cout<<"Choice: ";
}
int Menu::readChoice() const{
    string line;
   getline(cin,line);
   string clean;
   if(line.size()!=1|| line[0]<'0'||line [0]>'9')return -1;
       return line[0]-'0';
}
bool Menu::readHexByte(const std::string& prompt, uint8_t& out )const{
      cout<<prompt;
       string line;
   getline(cin,line);
   string clean;
   for (char c:line) if( c!=' ' && c!='\t')clean+=c;
   int value;
   if(!hex_to_byte(clean,value)){
    cout<<"Invalid input.Enter 1 or2 hex digits(00-FF)\n";
    return false;
   }
   out=static_cast<uint8_t>(value);
   return true;

}
void Menu::handleLoad(){
    cout<<"Filename: ";
    string filename;
    getline(cin,filename);
    uint8_t start;
    if(!readHexByte("Start address(hex,even,00-fD): ",start))return;
    if(machine.loadProgram(filename,start)){
        programLoaded=true;
        cout<<"Program loaded successfully.\n";
        showState();
    }
    else cout<<"Loaded failed:"<< machine.getLoadError()<<"\n";
}
void Menu::handleEditMemory(){
    uint8_t address ,value;
    if(!readHexByte("Memory address (hex):",address))return;
    if(!readHexByte("New value(hex)",value))return;
    if(machine.editMemory(address,value))cout<<"Memory updated\n";
    else cout<<"Invalid memory address\n";
}
void Menu::handleEditRegister(){
    uint8_t index ,value;
    if(!readHexByte("Register number(hex,0-F):",index))return;
    if(!readHexByte("New value(hex)",value))return;
    if(machine.editRegister(index,value))cout<<" Register updated\n";
    else cout<<"Invalid register number\n";
}
void Menu::handleSetPC(){
    uint8_t address;
    if(!readHexByte("New PC (hex,even,below FF):",address))return;
    if(machine.setPC(address))cout<<"PC updated \n";
    else cout<<"Invalid PC (must be even and below FF) \n";
}
RunMode Menu::chooseRunMode()const{
    while ((true))
    {
       cout<<"Run mode:\n"
       <<"1.Continous(run to halt)\n"
       <<"2.Step by step\n"
       <<"choice:";
       int choice=readChoice();
       if(choice==1)return RunMode::CONTINUOUS;
       if(choice==2)return RunMode::STEP_BY_STEP;
       else cout<<"Invalid Choice \n";

    }
    
}
void Menu::waitForEnter()const{
    cout<<"Press Enter for next step...";
    string dummy;
    getline(cin,dummy);
}
void Menu::handleRun(){
    if(!programLoaded){
        cout<<"Load a program first\n";
        return;
    }
    RunMode mode=chooseRunMode();
    ExecutionStatus status=ExecutionStatus::Running;
    if(mode==RunMode::CONTINUOUS){
        status=machine.runToHalt();
        showState();
    }
        else{
            while (status==ExecutionStatus::Running) {
            status=machine.step();
            showState();
            if(status==ExecutionStatus::Running)waitForEnter();
    }
   }
showStatus(status);
if(askExitOrReload())exitRequested=true;
}
void Menu::showState() const{
    cout<<machine.getStateText()<<"\n";
}
void Menu::showStatus(ExecutionStatus status) const{
    switch(status){
        case ExecutionStatus::Halted:
        cout<<"Program halted.\n";
        break;
        case ExecutionStatus::Invalid_Instruction:
        cout<<"Stopped :invalid instruction\n";
        break;
        case ExecutionStatus::Invalid_Address:
        cout<<"Stopped :invalid address \n";
        break;
        case ExecutionStatus::Running:
        cout<<"Stopped:step limit reached (possible infinite loop)\n";
        break;

    }
}
bool Menu::askExitOrReload() const{
    while(true){
        cout<<"Load another program \n"
        <<"2.Exit"
        <<"Choice: ";
        int choice=readChoice();
        if(choice ==1)return false;
        if(choice ==2) return true;
        cout<<"Invalid choice \n";
    }
}
