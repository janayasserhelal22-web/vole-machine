#include "Menu.h"
#include "VoleMachine.h"
int main(){
    VoleMachine machine;
    Menu menu(machine);
    menu.start();
    return 0;
}