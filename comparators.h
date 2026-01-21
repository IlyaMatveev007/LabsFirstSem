#ifndef _comparators_h_
#define _comparators_h_


int comp1(const void *a, const void *b);
int comp2(const void *a, const void *b);
int comp3(const void *a, const void *b);
int comp4(const void *a, const void *b);
int comp5(const void *a, const void *b);
int comp6(const void *a, const void *b);
int (*selectComp(int order, int type))(const void *, const void *);


#endif