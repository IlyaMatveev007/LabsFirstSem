#include "mystring.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

char *readLine(const char *prompt)
{
    char *readedString = malloc(1);
    if (readedString == NULL)
    {
        return NULL;
    }
    readedString[0] = '\0';
    char buffer[11];
    printf("%s", prompt);
    int result = scanf("%10[^\n]", buffer);

    while (result == 1)
    {
        int bufferPosition = 0;
        while (buffer[bufferPosition] != '\0')
        {
            bufferPosition++;
        }
        readedString = realloc(readedString, strLen(readedString) + bufferPosition + 1);
        if (readedString == NULL)
        {
            return NULL;
        }
        strCat(readedString, buffer);
        if (bufferPosition == 10)
        {
            result = scanf("%10[^\n]", buffer);
        }
        else
        {
            result = 0;
        }
    }
    if (result == EOF)
    {
        free(readedString);
        return NULL;
    }
    scanf("%*1[\n]");
    return readedString;
}

const char *strChr(const char *string, char c)
{
    while (*string != '\0')
    {
        if (*string == c)
        {
            return string;
        }
        string++;
    }
    return NULL;
}

char *strTok(char *string, const char *divider)
{
    static char *last;
    if (string)
    {
        last = string;
    }
    if (!last)
    {
        return NULL;
    }
    char *start = last;
    char *end = last;
    while (*start != '\0' && strChr(divider, *start))
    {
        start++;
    }
    end = start;
    while (*end != '\0' && !strChr(divider, *end))
    {
        end++;
    }
    if (*end == '\0')
    {
        if (start == end)
        {
            last = NULL;
            return NULL;
        }
        last = NULL;
        return start;
    }
    *end = '\0';
    last = end + 1;
    return start;
}

char *strDup(const char *string)
{
    int size = strLen(string);
    char *newString = malloc((size + 1) * sizeof(char));
    for (int i = 0; i <= size; i++)
    {
        newString[i] = string[i];
    }
    return newString;
}

size_t strLen(const char *str)
{
    const char *s;

    for (s = str; *s; ++s)
        ;
    return (s - str);
}

void strCat(char *string1, const char *string2)
{
    int len1 = strLen(string1);
    int len2 = strLen(string2);

    for (int i = 0; i <= len2; i++)
    {
        string1[len1 + i] = string2[i];
    }
}