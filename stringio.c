#include "stringio.h"
#include <stdlib.h>

void sortString(List *list)
{
    while (list->head != NULL && (list->head->ch == ' ' || list->head->ch == '\t'))
    {
        Node *tmp = list->head;
        list->head = list->head->next;
        free(tmp);
    }
    if (list->head == NULL) return;
    Node *nowNode = list->head;
    Node *previous = NULL;
    Node *wordStart = list->head;
    bool inWord = false;

    while (nowNode != NULL)
    {
        char ch = nowNode->ch;
        if (ch == ' ' || ch == '\t')
        {
            if (inWord)
            {
                Node *next = nowNode->next;
                nowNode->next = NULL;
                sortWord(wordStart);
                nowNode->next = next;
                inWord = false;
            }
            nowNode->ch = ' ';
            if (previous != NULL && previous->ch == ' ')
            {
                Node *tmp = nowNode->next;
                previous->next = tmp;
                free(nowNode);
                nowNode = tmp;
                continue;
            }
        }
        else
        {
            if (!inWord)
            {
                wordStart = nowNode;
                inWord = true;
            }
        }
        previous = nowNode;
        nowNode = nowNode->next;
    }
    if (inWord)
    {
        sortWord(wordStart);
    }
}


Node *sortType(Node *list, CharType type)
{
    Node *lastPos = list;
    Node *nowIndex = list;
    while (nowIndex != NULL)
    {
        if (defineType(nowIndex->ch) == type)
        {
            char tmp = nowIndex->ch;
            nowIndex->ch = lastPos->ch;
            lastPos->ch = tmp;
            lastPos = lastPos->next;
        }
        nowIndex = nowIndex->next;
    }
    return lastPos;
}

void sortWord(Node *list)
{
    Node *lastPos = sortType(list, Vowel);
    sortType(lastPos, NonVowel);
}

bool comp(char a, char b)
{
    CharType typeA = defineType(a);
    CharType typeB = defineType(b);

    return typeA <= typeB;
}

CharType defineType(char a)
{
    for (int i = 0; i < vowelsCount; i++)
    {
        if (vowels[i] == a)
            return Vowel;
    }
    for (int i = 0; i < nonVowelsCount; i++)
    {
        if (nonVowels[i] == a)
            return NonVowel;
    }
    return Other;
}