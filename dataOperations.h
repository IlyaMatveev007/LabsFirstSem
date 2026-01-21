#ifndef _dataOperations_h_
#define _dataOperations_h_

#include "dataStruct.h"
#include <stdlib.h>

DataStruct *generateDataArray(size_t size);
void freeDataArray(DataStruct *dataArray, size_t size);
char *generateString(size_t size);

#endif