#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include "read.h"

float nextY(float a, float n, float y)
{
    return (y / (n * n)) * ((n * n - 1) + 0.5f * (n + 1)
     * (a / powf(y, n)) - 0.5f * (n - 1) * (powf(y, n) / a));
}

float calculateY(float a, float n, float accuracy, int *countOfIterations)
{
    float startNumber = 1.0f;
    float nowY = 0.0f;
    float lastY = nowY + accuracy + 1;
    int iterations = 0;
    do
    {
        nowY = startNumber++;
        lastY = nowY + accuracy + 1;
        iterations = 0;
        while (fabs(nowY - lastY) > accuracy)
        {
            iterations++;
            lastY = nowY;
            nowY = nextY(a, n, nowY);
            if (isinf(nowY))
                break;
        }
    } while (isinf(nowY) || nowY < 0);
    *countOfIterations = iterations;
    return nowY;
}

bool readCorrectData(float *n, float *a, float *countOfIterations)
{
    bool result = true;
    result = result && readFloat(n, "n");
    result = result && readFloat(a, "a");
    result = result && readFloat(countOfIterations, "accuracy");
    return result;
}

int main()
{
    float n, a, accuracy;
    int countOfIterations;
    while (!readCorrectData(&n, &a, &accuracy))
    {
        printf("Input correct data!\n");
    }
    float answer = calculateY(a, n, accuracy, &countOfIterations);
    printf("%.7g %d\n", answer, countOfIterations);
    printf("%.7g\n", powf(a, 1 / n));
    return 0;
}
