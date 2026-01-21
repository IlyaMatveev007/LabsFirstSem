#include "dataOperations.h"

#include <time.h>

char *generateString(size_t size)
{
    char *str = (char *)malloc((size + 1) * sizeof(char));
    if (!str)
    {
        return NULL;
    }
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    srand((unsigned int)(time(NULL) + clock()));
    for (size_t i = 0; i < size; i++)
    {
        int key = rand() % (sizeof(charset) - 1);
        str[i] = charset[key];
    }
    str[size] = '\0';
    return str;
}

DataStruct *generateDataArray(size_t size)
{
    DataStruct *dataArray = (DataStruct *)malloc(size * sizeof(DataStruct));
    if (!dataArray)
    {
        return NULL;
    }
    srand((unsigned int)time(NULL));
    for (size_t i = 0; i < size; i++)
    {
        dataArray[i].id = rand() % size;
        dataArray[i].level = rand() % 5;
        dataArray[i].string = generateString(10 + (rand() % 91));
    }
    return dataArray;
}

void freeDataArray(DataStruct *dataArray, size_t size)
{
    if (!dataArray)
    {
        return;
    }
    for (size_t i = 0; i < size; i++)
    {
        free(dataArray[i].string);
    }
    free(dataArray);
}
