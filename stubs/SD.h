#pragma once
#include "FS.h"
#define FILE_READ "r"
struct SDStub { File open(const char*, const char* = "r"){return File();} } ;
static SDStub SD;
