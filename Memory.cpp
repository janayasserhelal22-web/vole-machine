#include "Memory.h"
#include<sstream>
#include<iomanip>
using namespace std;
Memory::Memory(){
    clear();
}
uint8_t Memory::read(uint8_t address )const{
    return cells[address];
}
void Memory:: write(uint8_t  address,uint8_t value){
   cells[address]=value;
}
bool Memory::isValidAddress(int address) const{
     return address>=0 && address<=255;
    
}
void Memory::clear(){
   for(int i=0;i<256;i++){
    cells[i]=0;
   }
}
bool Memory::loadBytes(uint8_t startAddress,const std::vector<uint8_t>& bytes){
    int start=static_cast<int>(startAddress);
    int s=static_cast<int>(bytes.size());
    int end=start+s;
    if (start % 2!= 0 || start>=0xFD || end>0XFE){
       return false; 
    }
    for(int i=0;i<s;i++){
        cells[start +i]=bytes[i];
    }
  return true;
}
 string Memory::asMatrix() const{
    ostringstream output;
    output<<hex << uppercase << setfill('0');
    for(int row=0;row<16;row++){ 
        output<<setw(2)<<row*16<<"|";
        for(int col=0;col<16;col++){
            int address=row*16+col;
        output<<setw(2)<<static_cast<int>(cells[address])<<" ";
        }
        output<<"\n";
    }
   return output.str();
 }

