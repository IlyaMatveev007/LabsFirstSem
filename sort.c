#include "sort.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

bool sort(size_t size, char* elem1, char* elem2, int (*comparator)(const void *, const void *))
{
    if (comparator(elem1, elem2) > 0)
    {
        for (size_t i = 0; i < size; i++)
        {
            char temp = *(elem1 + i);
            *(elem1 + i) = *(elem2 + i);
            *(elem2 + i) = temp;
        }
        return false;
    }
    return true;
}

void oddEvenSort(void *base, size_t num, size_t size, int (*comparator)(const void *, const void *))
{
    if (num < 2)
    {
        return;
    }
    bool isSorted = false;
    char *arr = (char *)base;
    while (!isSorted)
    {
        isSorted = true;
        for (size_t i = 1; i + 1 < num; i += 2)
        {
            char *elem1 = arr + i * size;
            char *elem2 = arr + (i + 1) * size;
            isSorted = sort(size, elem1, elem2, comparator) && isSorted;
        }
        for (size_t i = 0; i + 1 < num; i += 2)
        {
            char *elem1 = arr + i * size;
            char *elem2 = arr + (i + 1) * size;
            isSorted = sort(size, elem1, elem2, comparator) && isSorted;
        }
    }
}

void binaryInsertionSort(void *base, size_t num, size_t size, int (*comparator)(const void *, const void *))
{
    char *arr = (char *)base;
    for (size_t i = 1; i < num; i++)
    {
        char *key = (char *)malloc(size * sizeof(char));
        if (!key)
        {
            return;
        }
        memcpy(key, arr + i * size, size);
        size_t left = 0;
        size_t right = i;
        while (left < right)
        {
            size_t mid = left + (right - left) / 2;
            if (comparator(key, arr + mid * size) < 0)
            {
                right = mid;
            }
            else
            {
                left = mid + 1;
            }
        }
        for (size_t j = i; j > left; j--)
        {
            memcpy(arr + j * size, arr + (j - 1) * size, size);
        }
        memcpy(arr + left * size, key, size);
        free(key);
    }
}

void (*selectSort(int sortType))(void *, size_t, size_t, int (*)(const void *, const void *))
{
    typedef void (*t_SortFunc)();
    t_SortFunc sortArray[3] = {qsort, oddEvenSort, binaryInsertionSort};
    return sortArray[sortType - 1];
}
