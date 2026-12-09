#include <iostream> 
#include "LinkedList.h"
using namespace std ;

TherapyPlanLinkedList::TherapyPlanLinkedList() {
    head = NULL;
    count = 0;
}

bool TherapyPlanLinkedList::isEmpty() const {
    return head == NULL;
} 

void TherapyPlanLinkedList::insertPlan(const TherapyPlan& plan){

    Node* newNode = new Node;
    newNode->data = plan;
    newNode->next = NULL;

    if (isEmpty()) {
        head = newNode;
    } else {
        Node* current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
    count++;
    cout<< "Therapy plan added successfully." << endl;
}

bool TherapyPlanLinkedList::deletePlan(int planId) {
    if (isEmpty()) {
        cout << " list is empty." << endl;
        return false;
    }

    Node* current = head;
    Node* previous = NULL;

    while (current != NULL && current->data.planId != planId) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        cout << "Therapy plan not found." << endl;
        return false;
    }

    if (previous == NULL) {
        head = current->next;
    } else {
        previous->next = current->next;
    }

    delete current;
    count--;
    cout << "Therapy plan deleted successfully." << endl;
    return true;
}

bool TherapyPlanLinkedList::searchPlan(int planId) const {
    Node* current = head;
    while (current != NULL) {
        if (current->data.planId == planId) {
            cout << current->data.planId << " - " << current->data.exerciseName << endl;
            cout << "Treatment:" << current->data.treatmentType << endl;
            cout << "Details:" << current->data.details << endl;
            cout << "Total Sessions:" << current->data.totalSessions << endl;
            cout << "Remaining Sessions:" << current->data.remainingSessions << endl;
            return true; 
        }
        current = current->next; 
    }
    cout << "Therapy plan not found." << endl; 
    return false;
}

bool TherapyPlanLinkedList::getPlan(int planId, TherapyPlan& plan) const {
    Node* current = head;
    while (current != NULL) {
        if (current->data.planId == planId) {
            plan = current->data; 
            return true; 
        }
        current = current->next; 
    }
    return false; 
}

bool TherapyPlanLinkedList::updatePlan(const TherapyPlan& plan) {
    Node* current = head;
    while (current != NULL) {
        if (current->data.planId == plan.planId) {
            current->data = plan; 
            cout << "Therapy plan updated successfully." << endl;
            return true; 
        }
        current = current->next; 
    }
    cout << "Therapy plan not found." << endl; 
    return false; 
}

bool TherapyPlanLinkedList::updateRemainingSessions(int planId, int newRemaining) {
    Node* current = head;
    while (current != NULL) {
        if (current->data.planId == planId) {
            current->data.remainingSessions = newRemaining; 
            cout << "Remaining sessions updated successfully." << endl;
            return true; 
        }
        current = current->next; 
    }
    cout << "Therapy plan not found." << endl; 
    return false; 
}

void TherapyPlanLinkedList::displayPlans() const {
    if (isEmpty()) {
        cout << "No therapy plans available." << endl;
        return;
    }

    Node* current = head;
    cout << "\n----Therapy Plans----\n" << endl;
    while (current != NULL) {
        cout << "Plan ID: " << current->data.planId << endl;
        cout << "Patient ID: " << current->data.patientId << endl;
        cout << "Exercise Name: " << current->data.exerciseName << endl;
        cout << "Treatment Type: " << current->data.treatmentType << endl;
        cout << "Details: " << current->data.details << endl;
        cout << "Total Sessions: " << current->data.totalSessions << endl;
        cout << "Remaining Sessions: " << current->data.remainingSessions << endl;
        cout << "---------------------" << endl;
        current = current->next;
    }
}

int TherapyPlanLinkedList::size() const {
    return count;
}

TherapyPlanLinkedList::~TherapyPlanLinkedList() {
    Node* current = head;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
    head = NULL;
    count = 0;
}

