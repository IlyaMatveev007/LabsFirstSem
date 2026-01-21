#include "arrayOperations.h"
#include <stdio.h>
#include "messages.h"
#include <stdlib.h>
#include "read.h"

bool compareFructions(const int num1, const int demon1, const int num2, const int demon2)
{
    return (num1 * demon2 >= num2 * demon1);
}

Errors insertElement(struct array *const arr, int position, const int element)
{
    if (position < 1)
    {
        return Incorrect_Position;
    }
    if (arr->filled == arr->size || arr->elements == NULL)
    {
        return Array_Out_Of_Memory;
    }
    if (position > arr->filled)
    {
        position = arr->filled + 1;
    }
    position--;
    for (int i = arr->filled; i > position; i--)
    {
        arr->elements[i] = arr->elements[i - 1];
    }
    arr->elements[position] = element;
    arr->filled++;
    return Correct;
}

Errors deleteElement(struct array *const arr, const int position)
{
    if (position < 1 || position > arr->filled)
    {
        return Incorrect_Position;
    }
    if (arr->elements == NULL)
    {
        return Memory_Error;
    }
    for (int i = position - 1; i < arr->filled - 1; ++i)
    {
        arr->elements[i] = arr->elements[i + 1];
    }
    arr->filled--;
    return Correct;
}

void findExtremes(const struct array *const arr1, const struct array *const arr2, int *const min, int *const max)
{
    *min = 0;
    *max = 0;
    for (int i = 0; i < arr1->filled; ++i)
    {
        if (!compareFructions(arr1->elements[i], arr2->elements[i], arr1->elements[*min], arr2->elements[*min]))
        {
            *min = i;
        }
        if (compareFructions(arr1->elements[i], arr2->elements[i], arr1->elements[*max], arr2->elements[*max]))
        {
            *max = i;
        }
    }
}

Errors printArray(const struct array *const arr)
{
    if (arr->filled == 0 || arr->elements == NULL)
    {
        printf("%s\n", emptyArray);
        return Correct;
    }
    
    for (int i = 0; i < arr->filled; i++)
    {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
    return Correct;
}

Errors calculate(struct array *const numerator, struct array *const denominator, FloatStruct *newArray)
{
    FloatStruct result = {NULL, 0};
    if (numerator->filled != denominator->filled || numerator->filled < 2)
    {
        return Incorrect_Size;
    }
    int maxElem = 0;
    int minElem = 0;
    findExtremes(numerator, denominator, &minElem, &maxElem);
    int i = 0;
    int minNumerator = numerator->elements[minElem];
    int minDenominator = denominator->elements[minElem];
    int maxNumerator = numerator->elements[maxElem];
    int maxDenominator = denominator->elements[maxElem];
    result.numbers = (float *)malloc(1 * sizeof(float));
    if (!result.numbers)
    {
        return Memory_Error;
    }
    result.numbers[0] = (float)minNumerator / (float)minDenominator;
    float biggest = (float)maxNumerator / (float)maxDenominator;
    if (minNumerator > maxNumerator)
    {
        int tmp = minNumerator;
        minNumerator = maxNumerator;
        maxNumerator = tmp;
    }
    if (minDenominator > maxDenominator)
    {
        int tmp = minDenominator;
        minDenominator = maxDenominator;
        maxDenominator = tmp;
    }
    deleteElement(numerator, minElem + 1);
    deleteElement(denominator, minElem + 1);
    if (maxElem > minElem)
    {
        maxElem--;
    }
    deleteElement(numerator, maxElem + 1);
    deleteElement(denominator, maxElem + 1);
    result.size++;
    while (i < numerator->filled)
    {
        if ((numerator->elements[i] > minNumerator && numerator->elements[i] < maxNumerator)
    && (denominator->elements[i] > minDenominator && denominator->elements[i] < maxDenominator))
        {
            result.numbers = realloc(result.numbers, (result.size + 1) * sizeof(float));
            if (!result.numbers)
            {
                return Memory_Error;
            }
            result.numbers[result.size] = (float)(numerator->elements[i]) / (float)(denominator->elements[i]);
            result.size++;
            deleteElement(numerator, i + 1);
            deleteElement(denominator, i + 1);
            continue;
        }
        i++;
    }
    result.numbers = realloc(result.numbers, (result.size + 1) * sizeof(float));
    if (!result.numbers)
    {
        return Memory_Error;
    }
    result.numbers[result.size] = biggest;
    result.size++;
    newArray->numbers = result.numbers;
    newArray->size = result.size;
    return Correct;
}

Errors changeArraySize(Array *const arr, const int size)
{
    if (size < 0)
    {
        return Incorrect_Size;
    }
    arr->elements = (int *)realloc(arr->elements, sizeof(int) * size);
    if (arr->elements == NULL)
    {
        return Memory_Error;
    }
    arr->size = size;

    return Correct;
}

Errors inicialiseArray(Array *const arr, const int size, const char *message)
{
    int *newArray = (int *)malloc(sizeof(int) * size);
    if (!newArray)
    {
        return Memory_Error;
    }
    free(arr->elements);
    arr->elements = newArray;
    arr->size = size;
    arr->filled = 0;
    for (arr->filled = 0; arr->filled < size; arr->filled++)
    {
        if (!getInt(&arr->elements[arr->filled], message))
        {
            free(arr->elements);
            return Memory_Error;
        }
    }
    return Correct;
}