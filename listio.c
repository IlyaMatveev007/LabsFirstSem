#include "listio.h"
#include <stdio.h>
#include <stdlib.h>

List *readString(const char *promt)
{
    printf("%s", promt);
    Node *head = NULL;
    Node *lastElem = NULL;
    char symbol = getchar();
    while (symbol != EOF && symbol != '\n')
    {
        if (head == NULL)
        {
            head = malloc(sizeof(Node));
            if (head == NULL)
            {
                return NULL;
            }
            head->ch = symbol;
            head->next = NULL;
            lastElem = head;
        }
        else
        {
            Node *newElement = malloc(sizeof(Node));
            if (newElement == NULL)
            {
                return NULL;
            }
            newElement->ch = symbol;
            lastElem->next = newElement;
            lastElem = newElement;
            newElement->next = NULL;
        }
        symbol = getchar();
    }
    if (symbol == EOF)
    {
        return NULL;
    }
    List *list = malloc(sizeof(List));
    list->head = head;
    return list;
}

bool printString(List *list)
{
    if (!list)
    {
        return false;
    }
    Node *current = list->head;
    printf("\"");
    while (current != NULL)
    {
        printf("%c", current->ch);
        current = current->next;
    }
    printf("\"\n");
    return true;
}

bool deleteNode(Node *node)
{
    if (!node)
    {
        return false;
    }
    Node *current = node;
    if (current->next == NULL)
    {
        free(current);
        return true;
    }
    deleteNode(current->next);
    free(current);
    return true;
}

bool deleteList(List *list)
{
    if (!list)
    {
        return false;
    }
    bool res = deleteNode(list->head);
    free(list);
    return res;
}

bool deleteSpaced(List **list)
{
    if (!(&list))
    {
        return false;
    }
    Node *current = (*list)->head;
    Node *nextElem = NULL;
    Node *previousElem = NULL;
    while (current != NULL && current->ch == ' ')
    {
        previousElem = current;
        nextElem = current->next;
        free(current);
        current = nextElem;
        (*list)->head = current;
    }
    while (current != NULL && current->next != NULL)
    {
        if (current->ch != ' ')
        {
            previousElem = current;
        }
        if (current->ch == ' ' && current->next->ch == ' ')
        {
            nextElem = current->next->next;
            free(current->next);
            current->next = nextElem;
        }
        else
        {
            current = current->next;
        }
    }
    if (current->ch == ' ')
    {
        deleteNode(previousElem->next);
        previousElem->next = NULL;
    }
    return true;
}
