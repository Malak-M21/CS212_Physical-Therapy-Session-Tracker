#ifndef STACK_H_INCLUDED
#define STACK_H_INCLUDED
#include "Patient.h" 

const int MAX_STACK = 100; 
extern Adjustment Adjustments[MAX_STACK];
extern int top;

bool isEmpty();
bool isFull();

void push(const Adjustment& adjustment);
bool pop(Adjustment& adjustment);
bool peek(Adjustment& adjustment);
int size();
void displayStack(); 

#endif // STACK_H_INCLUDED