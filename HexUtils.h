#ifndef HEXUTILS_H
#define HEXUTILS_H

#include<string>

bool char_hex(char c);
bool string_hex(const std::string& s);
int hex_to_int(char c);
std::string byte_to_hex(int value);
bool hex_to_byte(const std::string& s, int &out);

#endif