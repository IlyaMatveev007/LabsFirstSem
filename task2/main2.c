#include "mystring.h"
#include <time.h>
#include <stdlib.h>
#include <stdio.h>

#define HELLO_MESSAGE ">"
#define dividerBase " \t"
#define dividerFirst '.'
#define dividerLast ';'

void findDots(const char *string, int *first, int *last)
{   
    if (!string)
    {
        return;
    }
    int firstDot = -1;
    int lastDot = -1;

    for (int i = 0; i < strLen(string); i++)
    {
        if (firstDot == -1 && *(string + i) == dividerFirst)
        {
            firstDot = i;
        }
        if (*(string + i) == dividerLast)
        {
            lastDot = i;
        }
    }
    *first = firstDot;
    *last = lastDot;
}

char *calculate(const char *str)
{
    char* strCopy = strDup(str);
    int first, last;
    findDots(strCopy, &first, &last);
    if (first != -1 && last != -1 && first >= last)
    {
        free(strCopy);
        strCopy = malloc(1);
        strCopy[0] = '\0';
        return strCopy;
    }
    char* usingStr = strCopy;
    if (last != -1)
    {
        usingStr[last] = '\0';
    }
    if (first != -1)
    {
        usingStr = usingStr + first + 1;
    }
    char* cleanedStr = malloc(strLen(usingStr) + 2);
    if (!cleanedStr)
    {
        return NULL;
    }
    cleanedStr[0] = '\0';
    int cleanedSize = 0;
    char* word = strTok(usingStr, dividerBase);
    while (word != NULL)
    {
        strCat(cleanedStr, word);
        strCat(cleanedStr, " ");
        cleanedSize += strLen(word) + 1;
        word = strTok(NULL, dividerBase);
    }
    if (cleanedSize == 0)
    {
        cleanedSize++;
    }
    cleanedStr = realloc(cleanedStr, cleanedSize);
    cleanedStr[cleanedSize - 1] = '\0';
    free(strCopy);
    return cleanedStr;
}

int main()
{
    char *str;
    str = readLine(HELLO_MESSAGE);
    while (str != NULL)
    {
        printf("Input string: \"%s\"\n", str);

        clock_t start = clock();
        char *calculatedString = calculate(str);
        if (!calculatedString)
        {
            free(calculatedString);
            free(str);
            return 1;
        }
        clock_t end = clock();
        float time = (float)(end - start) / CLOCKS_PER_SEC;
        printf("Time - %f\n", time);
        printf("Processed string: \"%s\"\n", calculatedString);
        free(str);
        free(calculatedString);
        str = readLine(HELLO_MESSAGE);
    }
    free(str);
    return 0;
}