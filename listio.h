#ifndef _read_h_
#define _read_h_

#include "list.h"
#include <stdbool.h>

List *readString(const char* promt);
bool printString(List *list);
bool deleteList(List *list);
bool deleteSpaced(List **list);

#endif