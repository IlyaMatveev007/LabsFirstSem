#ifndef _dialog_h_

#define _dialog_h_
#include "arrayStruct.h"
#include "errors.h"

Errors dialogInsert(Array* numerator, Array* denominator);
Errors dialogDelete(Array* numerator, Array* denominator);
Errors dialogCalculate(Array* numerator, Array* denominator);
Errors dialogChangeSize(Array* numerator, Array* denominator);
Errors dialogPrint(Array* numerator, Array* denominator);
Errors dialogInicialize(Array* numerator, Array* denominator);

#endif