#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include "read.h"

float nextY(float a, float n, float y)
{
    return (y / (n * n)) * ((n * n - 1) + 0.5f * (n + 1)
     * (a / powf(y, n)) - 0.5f * (n - 1) * (powf(y, n) / a));
}

float calculateY(float a, float n, int countOfIterations)
{
    float startNumber = 1.0f;
    float nowY = 0.0f;
    do
    {
        nowY = startNumber++;
        for (int i = 0; i < countOfIterations; i++)
        {
            nowY = nextY(a, n, nowY);
            if (isinf(nowY))
                break;
        }
    } while (isinf(nowY) || nowY < 0);

    return nowY;
}

bool readCorrectData(float *n, float *a, int *countOfIterations)
{
    bool result = true;
    result = result && readFloat(n, "n");
    result = result && readFloat(a, "a");
    result = result && readInt(countOfIterations, "count of iterations");
    return result;
}

int main()
{
    float n;
    float a;
    int countOfIterations;
    while (!readCorrectData(&n, &a, &countOfIterations))
    {
        printf("Input correct data!\n");
    }
    float answer = calculateY(a, n, countOfIterations);
    printf("%.7g\n", answer);
    printf("%.7g\n", powf(a, 1 / n));
    return 0;
}
