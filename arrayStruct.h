#ifndef _arrayStruct_h_
#define _arrayStruct_h_

struct array
{
    int *elements;
    int size;
    int filled;
};

struct floatStruct
{
    float *numbers;
    int size;
};

typedef struct array Array;
typedef struct floatStruct FloatStruct;

#endif