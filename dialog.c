#include "dialog.h"
#include "messages.h"
#include <limits.h>
#include "read.h"
#include "arrayOperations.h"
#include <stdio.h>
#include <stdlib.h>

Errors dialogInsert(Array *numerator, Array *denominator)
{
    unsigned int arrayChoice, position;
    int element;
    Errors result;
    if (!readLimitedUnsignedInt(&arrayChoice, selectArray, 1, 2))
    {
        return Memory_Error;
    }
    Array *selectedArray = (arrayChoice == 1) ? numerator : denominator;
    if (!readLimitedUnsignedInt(&position, inputInsertPosition, 0,
                                INT_MAX))
    {
        return Memory_Error;
    }
    if (!readLimitedInt(&element, inputInsertElement, INT_MIN, INT_MAX))
    {
        return Memory_Error;
    }

    result = insertElement(selectedArray, position, element);
    switch (result)
    {
    case Incorrect_Position:
        printf("%s\n", incorrectPosition);
        break;
    case Array_Out_Of_Memory:
        printf("Array out of memoty\n");
        break;
    case Memory_Error:
        return Memory_Error;
    default:
        break;
    }
    return Correct;
}

Errors dialogDelete(Array *numerator, Array *denominator)
{
    unsigned int arrayChoice;
    unsigned int position;
    Errors result;
    if (!readLimitedUnsignedInt(&arrayChoice, selectArray, 1, 2))
    {
        return Memory_Error;
    }
    Array *selectedArray = (arrayChoice == 1) ? numerator : denominator;
    if (!readLimitedUnsignedInt(&position, inputDeletePosition, 0, selectedArray->filled))
    {
        return Memory_Error;
    }
    result = deleteElement(selectedArray, position);
    switch (result)
    {
    case Incorrect_Position:
        printf("%s\n", incorrectPosition);
        break;
    case Memory_Error:
        return Memory_Error;
    default:
        break;
    }
    return Correct;
}

Errors dialogCalculate(Array *numerator, Array *denominator)
{
    FloatStruct newArray;
    Errors result = calculate(numerator, denominator, &newArray);

    switch (result)
    {
    case Incorrect_Size:
        printf("%s\n", incorrectSize);
        return Correct;
        break;
    case Memory_Error:
        return Memory_Error;
    default:
        break;
    }
    printf("New array:\n");
    for (int i = 0; i < newArray.size; i++)
    {
        printf("%f ", newArray.numbers[i]);
    }
    printf("\n");
    free(newArray.numbers);
    return Correct;
}

Errors dialogChangeSize(Array *numerator, Array *denominator)
{
    unsigned int newSize;
    unsigned int arrayChoice;
    Errors result;
    if (!readLimitedUnsignedInt(&arrayChoice, selectArray, 1, 2))
    {
        return Memory_Error;
    }
    Array *selectedArray = (arrayChoice == 1) ? numerator : denominator;
    if (!readLimitedUnsignedInt(&newSize, writeNewSize, 1, INT_MAX))
    {
        return Memory_Error;
    }
    result = changeArraySize(selectedArray, newSize);
    switch (result)
    {
    case Memory_Error:
        return Memory_Error;
        break;
    case Incorrect_Size:
        printf("%s\n", incorrectSize);
        break;
    default:
        break;
    };
    return Correct;
}
Errors dialogInicialize(Array *numerator, Array *denominator)
{
    if (!readLimitedInt(&(numerator->size), inputNumeratorSize, 0, INT_MAX) || !readLimitedInt(&(denominator->size), inpunDemoninatorSize, 0, INT_MAX))
    {
        return Memory_Error;
    }
    numerator->filled = 0;
    denominator->filled = 0;
    Errors result = Correct;
    if (inicialiseArray(numerator, numerator->size, "write numerator element") != Correct || inicialiseArray(denominator, denominator->size, "Write denominator element") != Correct)
    {
        result = Memory_Error;
    }
    return result;
}
