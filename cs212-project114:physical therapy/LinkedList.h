
#ifndef LINKEDLIST_H_INCLUDED
#define LINKEDLIST_H_INCLUDED
#include "Patient.h"

class TherapyPlanLinkedList
{
private:
    struct Node
    {
        TherapyPlan data;
        Node* next;
    };
    Node*head;
    int count;

public:
    TherapyPlanLinkedList();

    ~TherapyPlanLinkedList();

    bool isEmpty()const;

    void insertPlan(const TherapyPlan&plan);

    bool deletePlan(int planId);

    bool searchPlan(int planId ) const;

    bool getPlan(int planId,TherapyPlan&plan) const ;

    bool updatePlan(const TherapyPlan&plan);

    bool updateRemainingSessions(int planId,int newRemaining);

    void displayPlans()const;

    int size ()const;

};


#endif // LINKEDLIST_H_INCLUDED