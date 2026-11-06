#ifndef MEMORY_H
#define MEMORY_H
#include<cstdint>
#include<vector>
#include<string>

class Memory{
    private:
    uint8_t cells[256];
    public:
    Memory();
    uint8_t read(uint8_t  address)const;
    void write(uint8_t  address,uint8_t value);
    bool loadBytes(
        uint8_t startAddress,
        const std::vector<uint8_t>& bytes);

   bool isValidAddress(int address)const;
   void clear();
   std::string asMatrix() const;

};
#endif

