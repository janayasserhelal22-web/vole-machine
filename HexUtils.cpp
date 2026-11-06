#include "HexUtils.h"
using namespace std;


bool char_hex(char c){

    if(c>='0'&& c<='9'){return true;}
    if(c>='a'&& c<='f'){return true;}
    if(c>='A'&& c<='F'){return true;}
      return false;

}

bool string_hex(const string& s){

 if(s.size()==0) return false;
 for(int i=0; i< s.size();i++){
    if(!char_hex(s[i])) { return false;}

 }
return true;

}

int hex_to_int(char c){

     if(c>='0'&& c<='9'){return c-'0';}
    if(c>='a'&& c<='f'){return c -'a'+10 ;}
    if(c>='A'&& c<='F'){return  c -'A'+10;}

    return -1;

}

string byte_to_hex (int value){
if(value<0 || value>255) {return "";}
    string digits ="0123456789ABCDEF";

    string result="";
    result+=digits[value/16];
    result+=digits[value%16];


    return result;
 }



 bool hex_to_byte(const string& s, int &out){

    if(!string_hex(s)) {return false;}

    if (s.size()>2) {return false;}

    int value=0;

    for( int i=0; i<s.size();i++){

        value=value*16+ hex_to_int(s[i]);

    }

    out= value;
    return true;
 }







