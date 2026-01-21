#include <stdio.h>
#include <stdlib.h>
#include "dataOperations.h"
#include "dataStruct.h"
#include <string.h>
#include <stdbool.h>
#include "comparators.h"
#include <unistd.h>
#include "sort.h"
#include <time.h>

int main(int argc, char *argv[])
{
    int sortType = 1, fieldType = 1, count = 1, arraysCount = 1, order = 1;
    int opt;
    bool printArrays = false;
    while ((opt = getopt(argc, argv, "a:f:c:n:o:h:p")) != -1)
    {
        switch (opt)
        {
        case 'a':
            sortType = atoi(optarg);
            break;
        case 'f':
            fieldType = atoi(optarg);
            break;
        case 'c':
            count = atoi(optarg);
            break;
        case 'o':
            order = atoi(optarg);
            break;
        case 'n':
            arraysCount = atoi(optarg);
            break;
        case 'h':
            printf("Usage: %s -a [1|2|3] -f [1|2|3] -c [count] -o[order] -n [arraysCount]\n", argv[0]);
            printf(" -a : Sort Type\n");
            printf(" -f : Field to sort by (1 for id, 2 for level, 3 for string)\n");
            printf(" -o : Order (0 for descending, 1 for ascending)\n");
            printf(" -c : Number of elements in each data array\n");
            printf(" -n : Number of data arrays to generate\n");
            return 0;
        case 'p':
            printArrays = true;
        break;
        default:
            fprintf(stderr, "Usage: %s -a [0|1] -f [1|2|3] -c [count] -n [arraysCount]\n", argv[0]);
            return 1;
            break;
        }
    }
    if (sortType < 1 || sortType > 3 || fieldType < 1 || fieldType > 3 || count < 1 || arraysCount < 1 || order < 0 || order > 1)
    {
        fprintf(stderr, "Invalid arguments. Use -h for help.\n");
        return 1;
    }
    clock_t total = 0;
    for (int i = 0; i < arraysCount; i++)
    {
        DataStruct *dataArray = generateDataArray((size_t)count);
        if (!dataArray)
        {
            fprintf(stderr, "Memory allocation failed\n");
            return 1;
        }

        if (printArrays)
        {
            printf("Unsorted Array %d:\n", i + 1);
            for (int j = 0; j < count; j++)
            {
                printf("ID: %zu, Level: %d, String: %s\n", dataArray[j].id, dataArray[j].level, dataArray[j].string);
            }
        }

        int (*comparator)(const void *, const void *) = selectComp(order, fieldType);
        void (*sortFunc)(void *, size_t, size_t, int (*)(const void *, const void *)) = selectSort(sortType);

        clock_t start = clock();
        sortFunc((void *)dataArray, (size_t)count, sizeof(DataStruct), comparator);
        clock_t end = clock();
        total += end - start;
        if (printArrays)
        {
            printf("Sorted Array %d:\n", i + 1);
            for (int j = 0; j < count; j++)
            {
                printf("ID: %zu, Level: %d, String: %s\n", dataArray[j].id, dataArray[j].level, dataArray[j].string);
            }
        }
        freeDataArray(dataArray, (size_t)count);
    }

    double timeSpent = (double)(total) / CLOCKS_PER_SEC;
    printf("%f", timeSpent);
    return 0;
}