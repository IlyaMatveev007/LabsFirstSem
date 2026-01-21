#ifndef _mystring_h
#define _mystring_h

#include <stddef.h>

char *readLine(const char *promt);
char *strTok(char *string, const char *divider);
char *strDup(const char *string);
size_t strLen(const char *string);
void strCat(char *string1, const char *string2);

#endif