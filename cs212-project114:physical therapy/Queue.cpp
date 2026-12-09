#include <iostream> 
#include "Queue.h" 
using namespace std ;

PatientQueue::PatientQueue() {
    frontNode = NULL;
    rearNode = NULL;
    count = 0;
}

PatientQueue::~PatientQueue() {
    while (frontNode != NULL) {
        QueueNode* temp = frontNode;
        frontNode = frontNode->next;
        delete temp;
    }
    rearNode = NULL;
    count = 0;
}

bool PatientQueue::isEmpty() const {
    return frontNode == NULL;
}

void PatientQueue::enqueue(int id, const string& name) {
    QueueNode* newNode = new QueueNode;
    newNode->patientId = id;
    newNode->name = name;
    newNode->next = NULL;

    if (isEmpty()) {
        frontNode = newNode;
        rearNode = newNode;
    } else {
        rearNode->next = newNode;
        rearNode = newNode;
    }
    count++;
    cout << "Patient added to the queue successfully." << endl;
}

bool PatientQueue::dequeue(int& patientId) {
    if (isEmpty()) {
        cout << "Queue is empty. No patient to dequeue." << endl;
        return false;
    }
    QueueNode* temp = frontNode;
    patientId = frontNode->patientId;
    cout << "Removed patient ID: " << temp->patientId << endl;
    cout << "Removed patient Name: " << temp->name << endl;

    frontNode = frontNode->next;
    if (frontNode == NULL) {
        rearNode = NULL;
    }
    delete temp;
    count--;
    return true;
}

void PatientQueue::front() const {
    if (isEmpty()) {
        cout << "Queue is empty." << endl;
        return;
    }
    cout << "Front patient ID: " << frontNode->patientId << endl;
    cout << "Front patient Name: " << frontNode->name << endl;
}

void PatientQueue::display() const {
    if (isEmpty()) {
        cout << "Queue is empty." << endl;
        return;
    }
    QueueNode* current = frontNode;
    cout << "\n----Patients Queue----\n" << endl;
    while (current != NULL) {
        cout << "Patient ID: " << current->patientId << endl;
        cout << "Patient Name: " << current->name << endl;
        cout << "---------------------" << endl;
        current = current->next;
    }
}

int PatientQueue::size() const {
    return count;
}

bool PatientQueue::contains(int id) const {
    QueueNode* current = frontNode;
    while (current != NULL) {
        if (current->patientId == id) {
            return true;
        }
        current = current->next;
    }
    return false;
}

bool PatientQueue::removeById(int id) {

    QueueNode* current = frontNode;
    QueueNode* previous = NULL;

    while (current != NULL && current->patientId != id) {
        previous = current;
        current = current->next; 
    }
    if (current == NULL) {
        return false;
    }
    if (previous == NULL) {
        frontNode = current->next;
    } else {
        previous->next = current->next;
    }
    if (current == rearNode) {
        rearNode = previous;
    }
    delete current;
    count--;
    return true;
}
    
