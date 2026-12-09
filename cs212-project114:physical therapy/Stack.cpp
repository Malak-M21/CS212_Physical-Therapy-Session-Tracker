#include <iostream>
#include "Stack.h"
using namespace std;

Adjustment Adjustments[MAX_STACK];
int top = -1;

bool isEmpty() {
    return top == -1;
}

bool isFull() {
    return top == MAX_STACK - 1;
}

void push(const Adjustment& adjustment) {
    if (isFull()) {
        cout << "Stack is full." << endl;
        return;
    }
    top++;
    Adjustments[top] = adjustment;
    cout << "Added successfully! \n";
}

bool pop(Adjustment& adjustment) {
    if (isEmpty()) {
        cout << "No adjustments to pop." << endl;
        return false;
    }
    adjustment = Adjustments[top];
    top--;
    return true;
}

bool peek(Adjustment& adjustment) {
    if (isEmpty()) {
        cout << "No adjustments to peek." << endl;
        return false;
    }
    adjustment = Adjustments[top];
    return true;
}
int size() {
    return top + 1;
}
void displayStack(){

    if (isEmpty()) {
        cout << "No adjustments recorded." << endl;
        return;
    }
    cout << "\n ----Recent SessionAdjustments----\n" << endl ;
    for (int i = top; i >= 0; i--) {
        cout << "Old Remaining Sessions: " << Adjustments[i].oldRemaining << endl;
        cout << "New Remaining Sessions: " << Adjustments[i].newRemaining << endl;

        cout << "\n---------------------\n" << endl; 
        cout << "Plan ID: " << Adjustments[i].planId << endl;
        cout << "Patient ID: " << Adjustments[i].patientId << endl;
        cout << "Session Date: " << Adjustments[i].sessionDate << endl;
        cout << "Change Description: " << Adjustments[i].changeDescription << endl;
        cout << "\n---------------------\n" << endl;
    }
}  