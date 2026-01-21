#include "read.h"
bool readFloat(float* n, const char* message)
{
    int res;
    float number;
    char last=0;
    do
    {
        printf("%s ", message);
        res = scanf("%f%c", &number, &last);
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
                printf("Incorrect input\n");
                res = 0;
                break;
        }
    } while (res < 1);
    return false;
}

bool readInt(int* n, const char* message)
{
    int res, number;
    char last=0;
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
                printf("Incorrect input\n");
                res = 0;
                break;
        }
    } while (res < 1);
    return false;
}
