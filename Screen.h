// screen.h

#ifndef SCREEN_H
#define SCREEN_H

#include <cstdint>
#include<string>

class Screen{
private:
    std::string output;
public:
    void display (uint8_t value) ;
    std::string  getOutput() const ;
    void clear();

};



#endif
