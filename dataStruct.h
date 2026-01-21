#ifndef _dataStruct_h_
#define _dataStruct_h_

#include <stdlib.h>

enum importance
{
    debug = 0,
    info = 1,
    warn = 2,
    error = 3,
    fatal = 4
};

typedef enum importance Importance;

struct dataStruct
{
    size_t id;
    Importance level;
    char *string;
};

typedef struct dataStruct DataStruct;

#endif