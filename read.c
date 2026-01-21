#include "read.h"

#include "messages.h"

bool getInt(int *n, const char *message)
{
    int res, number;
    char last = 0;
    do
    {
        printf("%s ", message);
        res = scanf("%d%c", &number, &last);
        switch (res)
        {
        case EOF:
            return false;
        case 1:
            printf("\n");
        case 2:
            if (last == '\n')
            {
                *n = number;
                return true;
            }
        default:
            scanf("%*[^\n]");
            printf("%s\n", incorrectInput);
            res = 0;
            break;
        }
    } while (res < 1);
}

bool readLimitedInt(int *n, const char *message, int min, int max)
{
    int number;
    if (!getInt(&number, message))
    {
        return false;
    }
    while (number < min || number > max)
    {
        printf("%s", incorrectInput);
        if (!getInt(&number, message))
        {
            return false;
        }
    }
    *n = number;
    return true;
}

bool readLimitedUnsignedInt(unsigned int *n, const char *message, unsigned int min, unsigned int max)
{
    unsigned int number = 0;
    if (!getUnsignedInt(&number, message))
    {
        return false;
    }
    while (number < min || number > max)
    {
        printf("%s", incorrectInput);
        if (!getUnsignedInt(&number, message))
        {
            return false;
        }
    }
    *n = number;
    return true;
}

bool getUnsignedInt(unsigned int *n, const char *message)
{
    int res;
    unsigned int number;
    char last = 0;
    do
    {
        printf("%s ", message);
        res = scanf("%u%c", &number, &last);
        switch (res)
        {
        case EOF:
            return false;
        case 1:
            printf("\n");
        case 2:
            if (last == '\n')
            {
                *n = number;
                return true;
            }
        default:
            scanf("%*[^\n]");
            printf("%s\n", incorrectInput);
            res = 0;
            break;
        }
    } while (res < 1);
}