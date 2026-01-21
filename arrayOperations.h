#ifndef _arrayOperations_h_
#define _arrayOperations_h_
#include <stdbool.h>
#include "arrayStruct.h"
#include "errors.h"

Errors insertElement(struct array *const arr, int position, const int element);
Errors deleteElement(struct array *const arr, const int position);
void findExtremes(const struct array *const arr1, const struct array *const arr2, int *const min, int *const max);
Errors printArray(const struct array *const arr);
Errors calculate(struct array *const numerator, struct array *const denominator, FloatStruct *newArray);
Errors changeArraySize(Array *const arr, const int size);
Errors inicialiseArray(Array *const arr, const int size, const char *message);

#endif