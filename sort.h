#ifndef _sort_h_
#define _sort_h_
#include <stdlib.h>

void oddEvenSort(void *base, size_t num, size_t size, int (*comparator)(const void *, const void *));
void binaryInsertionSort(void *base, size_t num, size_t size, int (*comparator)(const void *, const void *));

void (*selectSort(int sortType))(void *, size_t, size_t, int (*)(const void *, const void *));

#endif