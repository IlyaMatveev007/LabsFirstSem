#ifndef _list_h_
#define _list_h_

struct node
{
    char ch;
    struct node* next;
};
struct list
{
    struct node* head;
};


typedef struct node Node;
typedef struct list List;


#endif