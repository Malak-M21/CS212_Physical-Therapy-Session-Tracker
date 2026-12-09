#ifndef QUEUE_H_INCLUDED
#define QUEUE_H_INCLUDED
#include <iostream>
#include <string> 
using namespace std;

class PatientQueue
{
    private:
     struct QueueNode
     {
        int patientId;
        string name;
         QueueNode* next;
     };
     QueueNode* frontNode; 
     QueueNode* rearNode;
     int count;
     public:
     PatientQueue();
     ~PatientQueue();
     bool isEmpty() const;
     
    bool contains(int id) const; 
    bool removeById(int id);

    void enqueue(int id, const string& name);
    bool dequeue(int& id);
    void front()const;
    void display()const;
    int size() const;
};

#endif // QUEUE_H_INCLUDED