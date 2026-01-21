#include "comparators.h"
#include "dataStruct.h"
#include <string.h>

int comp1(const void *a, const void *b)
{
    DataStruct *dataA = (DataStruct *)a;
    DataStruct *dataB = (DataStruct *)b;
    return (dataA->id - dataB->id);
}

int comp2(const void *a, const void *b)
{
    DataStruct *dataA = (DataStruct *)a;
    DataStruct *dataB = (DataStruct *)b;
    return (dataA->level - dataB->level);
}
int comp3(const void *a, const void *b)
{
    DataStruct *dataA = (DataStruct *)a;
    DataStruct *dataB = (DataStruct *)b;
    return strcmp(dataA->string, dataB->string);
}
int comp4(const void *a, const void *b)
{
    return comp1(a, b) * (-1);
}
int comp5(const void *a, const void *b)
{
    return comp2(a, b) * (-1);
}

int comp6(const void *a, const void *b)
{
    return comp3(a, b) * (-1);
}

int (*selectComp(int order, int type))(const void *, const void *)
{
    typedef int (*t_MyFunc)();
    t_MyFunc compArray[6] = {comp1, comp2, comp3, comp4, comp5, comp6};
    int index = type - 1;
    if (!order)
    {
        index += 3;
    }
    return compArray[index];
}
