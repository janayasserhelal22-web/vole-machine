//screen.cpp

#include "Screen.h"
#include "HexUtils.h"
using namespace std;

void Screen::display(uint8_t value){

    output+=byte_to_hex(value);
    output+='\n';
}

string Screen :: getOutput() const{

    return output;
}

void Screen::clear(){
output="";

}
