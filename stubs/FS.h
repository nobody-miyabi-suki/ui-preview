#pragma once
#include "Arduino.h"
class File { public:
 File(){} operator bool() const {return false;}
 int read(uint8_t*, size_t){return 0;} int available(){return 0;}
 uint32_t position(){return 0;} uint32_t size(){return 0;} bool seek(uint32_t){return true;} void close(){}
 bool isDirectory(){return false;} File openNextFile(){return File();} const char* name(){return "";} };
