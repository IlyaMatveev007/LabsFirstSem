#include <stdio.h>
#include "listio.h"
#include <stdlib.h>
#include "stringio.h"

#define PROMT ">"

int main()
{
    List *list = readString(PROMT);

    while (list != NULL)
    {
        sortString(list);
        printString(list);
        deleteList(list);
        list = readString(PROMT);
    }
    return 0;
}