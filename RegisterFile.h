#ifndef REGISTERFILE_H
#define REGISTERFILE_H

#include<string>
#include<cstdint>
using namespace std;


class RegisterFile{
private:
    uint8_t regs[16];
public:
   RegisterFile();
    uint8_t read( uint8_t index)const;
    void write( uint8_t index,uint8_t value);
    bool isValidIndex(int index)const;
    void clear();
    std::string asString()const;
};
#endif
