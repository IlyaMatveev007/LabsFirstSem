#ifndef _read_h_
#define _read_h_

#include <stdbool.h>
#include <stdio.h>


bool getUnsignedInt(unsigned int *n, const char *message);
bool getInt(int *n, const char *message);
bool readLimitedInt(int *n, const char *message, int min, int max);
bool readLimitedUnsignedInt(unsigned int *n, const char *message, unsigned int min, unsigned int max);

#endif