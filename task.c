#include <stdio.h>
#include <stdbool.h>

bool getInputFloat(float *res)
{
    float result = 0;
    if (scanf("%f", &result) != 1)
    {
        scanf("%*s");
        *res = 0;
        return false;
    }
    *res = result;
    return true;
}

bool getInputInt(int *res)
{
    int result = 0;
    if (scanf("%d", &result) != 1)
    {
        scanf("%*s");
        *res = 0;
        return false;
    }
    *res = result;
    return true;
}

int countLength(int number)
{
    int count = 0;
    while (number > 0)
    {
        number /= 10;
        count++;
    }
    return count;
}

int powInt(int number, int level)
{
    unsigned long long raisedNumber = 1;
    for (int i = 0; i < level; i++)
    {
        raisedNumber *= number;
    }
    return raisedNumber;
}

bool checkIfIsArmstrong(int number)
{
    int usingNumber = number;
    unsigned long long summ = 0;
    int length = countLength(number);
    while (usingNumber > 0)
    {
        int digit = usingNumber % 10;
        usingNumber /= 10;
        summ += powInt(digit, length);
    }
    if (summ == number)
    {
        return true;
    }
    return false;
}

void findNumbers(int left, int right)
{
    for (int i = left; i < right; i++)
    {
        if (checkIfIsArmstrong(i))
        {
            printf("%d ", i);
        }
    }
    printf("\n");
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

int main()
{
    int left, right;
    bool result = true;
    while (true)
    {
        result = true;
        result = result && readInt(&left, "input left");
        result = result && readInt(&right, "input rigth");
        if (!result) {
            return 1;
        }
        if (!(left > right || (left < 0 || right <= 0))) break;
        printf("Incorrect range, try again\n");
    }
    findNumbers(left, right);

    return 0;
}

