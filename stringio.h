#ifndef _string_h_
#define _string_h_

#include "list.h"
#include <stdbool.h>

static const char nonVowels[] = {'b', 'c', 'd', 'f', 'g', 'h', 'j', 'k', 'l', 'm',
                             'n', 'p', 'q', 'r', 's', 't', 'v', 'w', 'x', 'y', 'z',
                             'B', 'C', 'D', 'F', 'G', 'H', 'J', 'K', 'L', 'M',
                             'N', 'P', 'Q', 'R', 'S', 'T', 'V', 'W', 'X', 'Y', 'Z'};
static const char vowels[] = {'a', 'e', 'i', 'o', 'u', 'A', 'E', 'I', 'O', 'U'};
static const int nonVowelsCount = 42;
static const int vowelsCount = 10;

enum charType  {
    Vowel = 1,
    NonVowel = 2,
    Other = 3
};
typedef enum charType CharType;

void sortString(List* list);
void sortWord(Node* list);

bool comp(char a, char b);
CharType defineType(char a);
Node *sortType(Node *list, CharType type);

#endif