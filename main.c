#include "read.h"
#include <limits.h>
#include "messages.h"
#include "arrayStruct.h"
#include "arrayOperations.h"
#include <stdlib.h>
#include <stdio.h>
#include "dialog.h"

int main()
{
    Array numerator = {NULL, 0, 0};
    Array denominator = {NULL, 0, 0};
    int choice = -1;
    printArray(&numerator);
    printArray(&denominator);
    while (choice != 0)
    {
        printf("%s", menuMessages);
        if (!readLimitedInt(&choice, writeYourChoice, 0, 6))
        {
            free(numerator.elements);
            free(denominator.elements);
            return 1;
        }
        switch (choice)
        {
        case 0:
            break;
        case 1:
            // Insert element
            if (dialogInsert(&numerator, &denominator) == Memory_Error)
            {
                free(numerator.elements);
                free(denominator.elements);
                return 1;
            }
            break;
        case 2:
            // Delete element
            if (dialogDelete(&numerator, &denominator) == Memory_Error)
            {
                free(numerator.elements);
                free(denominator.elements);
                return 1;
            }
            break;
        case 3:
            // Calculate
            if (dialogCalculate(&numerator, &denominator) == Memory_Error)
            {
                free(numerator.elements);
                free(denominator.elements);
                return 1;
            }
            break;
        case 4:
            // Print arrays
            break;
        case 5:
            // Change array size
            if (dialogChangeSize(&numerator, &denominator) == Memory_Error)
            {
                free(numerator.elements);
                free(denominator.elements);
                return 1;
            }
            break;
        case 6:
            if (dialogInicialize(&numerator, &denominator) == Memory_Error)
            {
                free(numerator.elements);
                free(denominator.elements);
                return 1;
            }
            break;
        default:
            printf("%s\n", incorrectChoice);
            break;
        }
        printArray(&numerator);
        printArray(&denominator);
    }
    free(numerator.elements);
    free(denominator.elements);
    return 0;
}