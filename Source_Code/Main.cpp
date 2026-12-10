#include <iostream>
#include <string>
#include <limits>
#include "Patient.h"
#include "BST.h"
#include "Queue.h"
#include "LinkedList.h"
#include "Stack.h"
#include "Operation.h"
using namespace std;

const int MAX_PATIENTS = 100;

BST tree;
TherapyPlanLinkedList plans;
PatientQueue waitingQueue ;
Patient patients[MAX_PATIENTS];
int patientCount = 0; 

int readInt(const string& msg) {
    int x ;
    cout << msg ;
    while(!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter an integer: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x ;
}

string readLine(const string& msg) {
    string s;
    cout << msg ;
    getline(cin, s);
    return s ; 
}    

void removeFromArray(int id) {
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            for (int j = i; j < patientCount - 1; j++) {
                patients[j] = patients[j + 1];
            }
            patientCount--;
            return;
        }
    }
}

void addPatient(){
    if (patientCount >= MAX_PATIENTS) {
        cout << "Patient list is full.\n";
        return;
}

Patient p;
p.id = readInt("Patient ID: ");
if (tree.search(p.id) != NULL) {
    cout << "Patient with this ID already exists.\n";
    return;
}
p.name = readLine("Patient Name: ");
p.age = readInt("Patient Age: ");
p.condition = readLine("Patient Condition: ");
if (tree.insert(p)) {
    patients[patientCount] = p;
    patientCount++;
    }
}

void searchPatient() {
    int id = readInt("Patient ID: ");
    Patient* p = tree.search(id);
    if (p == NULL) {
        cout << "Patient not found.\n";
    return;
    } 
    cout << "\nPatient found:\n";
    cout << "ID: " << p->id << endl;
    cout << "Name: " << p->name << endl;
    cout << "Age: " << p->age << endl;
    cout << "Condition: " << p->condition << endl;
} 

void deletePatient() {
    int id = readInt("Patient ID to delete: ");
    if (tree.remove(id)) {
        removeFromArray(id);
        waitingQueue.removeById(id);
    }
}

void patientsMenu() {
    int choice;
    do {
        cout << "\n----Patients Menu----\n";
        cout << "1. Add Patient\n";
        cout << "2. Search Patient\n";
        cout << "3. Delete Patient\n";
        cout << "4. Display All Patients (sorted by ID)\n";
        cout << "5. Display patients (preorder)\n";
        cout << "6. Number of Patients\n";
        cout << "0. Back to Main Menu\n";
        choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1:
                addPatient();
                break;
            case 2:
                searchPatient();
                break;
            case 3:
                deletePatient();
                break;
            case 4:
                tree.inorder();
                break;
            case 5:
                tree.preorder();
                break;
            case 6:
                cout << "Total Patients: "  << tree.size() << endl;
                break;
            case 0: 
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
} while (choice != 0);
}

void addPlan() {
    TherapyPlan plan;
    TherapyPlan temp;

    plan.planId = readInt("Plan ID: ");

    if(plans.getPlan(plan.planId, temp)) {
        cout << "Therapy plan with this ID already exists.\n";
        return;
    }
    plan.patientId = readInt("Patient ID: ");
    if (tree.search(plan.patientId) == NULL) {
        cout << "Patient with this ID does not exist! Add the patient first.\n";
        return;
    }

    plan.exerciseName = readLine("Exercise Name: ");
    plan.treatmentType = readLine("Treatment Type: ");
    plan.details = readLine("Details: ");
    plan.totalSessions = readInt("Total Sessions: ");

    if(plan.totalSessions <= 0) {
        cout << "Total sessions must be greater than 0.\n";
        return;
    }
    plan.remainingSessions = plan.totalSessions;
    plans.insertPlan(plan);
}   

void editPlan() {
    int id = readInt("Enter Plan ID to edit: ");
    TherapyPlan plan;
    if (!plans.getPlan(id, plan)) {
        cout << "Therapy plan not found.\n";
        return;
    }
    plan.exerciseName = readLine("New Exercise Name: ");
    plan.treatmentType = readLine("New Treatment Type: ");
    plan.details = readLine("New Details: ");
    plans.updatePlan(plan);
}    

void plansMenu() {
    int choice;
    do {
        cout << "\n----Therapy Plans Menu----\n";
        cout << "1. Add Therapy Plan\n";
        cout << "2. Search Therapy Plan\n";
        cout << "3. Edit Therapy Plan\n";
        cout << "4. Delete Therapy Plan\n";
        cout << "5. Display All Therapy Plans\n";
        cout << "6. Number of Therapy Plans\n";
        cout << "0. Back to Main Menu\n";
        choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1:
                addPlan();
                break;
            case 2: 
                plans.searchPlan(readInt("Plan ID to search: "));
                break;
            case 3:
                editPlan();
                break;
            case 4:
                plans.deletePlan(readInt("Plan ID to delete: "));
                break;
            case 5:
                plans.displayPlans();
                break;
            case 6:
                cout << "Total Therapy Plans: " << plans.size() << endl;
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);
}

void recordSession(){
    int id = readInt("Enter Plan ID for the session: ");
    TherapyPlan plan;
    if (!plans.getPlan(id, plan)) {
        cout << "Therapy plan not found.\n";
        return;
    }
    if (plan.remainingSessions <= 0) {
        cout << "No remaining sessions for this plan.\n";
        return;
    }
    if (isFull()){
        cout << "Adjustment history is full!\n";
        return;
    }
    Adjustment adj;
    adj.planId = plan.planId;
    adj.patientId = plan.patientId;
    adj.oldRemaining = plan.remainingSessions;
    adj.newRemaining = plan.remainingSessions - 1;
    adj.sessionDate = readLine("Session Date : ");
    adj.changeDescription = readLine("Change Description: ");
    push(adj);
    plans.updateRemainingSessions(plan.planId, adj.newRemaining);
}

void undoLastAdjustment() {
    Adjustment adj;
    if (pop(adj)) {
        plans.updateRemainingSessions(adj.planId, adj.oldRemaining);
        cout << "Last adjustment undone successfully.\n";
    } else {
        cout << "No adjustments to undo.\n";
    }
}

void showLastAdjustments() {
    Adjustment adj;
    if (peek(adj)) {
        cout << "\n----Last Adjustment----\n";
        cout << "Plan ID: " << adj.planId << endl;
        cout << "Patient ID: " << adj.patientId << endl;
        cout << "Old Remaining Sessions: " << adj.oldRemaining << endl;
        cout << "New Remaining Sessions: " << adj.newRemaining << endl;
        cout << "Session Date: " << adj.sessionDate << endl;
        cout << "Change Description: " << adj.changeDescription << endl;
    }
}

void sessionsMenu(){
    int choice;
    do {
        cout << "\n----Sessions Menu----\n";
        cout << "1. Record a session\n";
        cout << "2. Undo last adjustment\n";
        cout << "3. Show last adjustment\n";
        cout << "4. Show all adjustments\n";
        cout << "0. Back to Main Menu\n";
        choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1:
                recordSession();
                break;
            case 2:
                undoLastAdjustment();
                break;
            case 3:
                showLastAdjustments();
                break;
            case 4:
                displayStack();
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);
}

void addToQueue() {
    int id = readInt(" Patient ID: ");
    Patient* p = tree.search(id);
    if (p == NULL) {
        cout << "Patient not found. Please add the patient first.\n";
        return;
    }
    if (waitingQueue.contains(id)) {
        cout << "Patient is already in the queue.\n";
        return;
    }
    string name;
    cout << "Enter patient name: ";
    getline(cin, name);
    waitingQueue.enqueue(id, name);
}

void callNextPatient() {
    int id;
    if (waitingQueue.dequeue(id)) {
        Patient* p = tree.search(id);
        if (p != NULL) {
            cout << "Age: " << p->age << endl;
            cout << "Condition: " << p->condition << endl;
        }
    }
}

void removeFromQueue() {
    int id = readInt("Enter Patient ID to remove from queue: ");
    if (waitingQueue.removeById(id)) {
        cout << "Patient removed from the queue.\n";
    } else {
        cout << "Patient not found in the queue.\n";
    }
}

void queueMenu() {
    int choice;
    do {
        cout << "\n----Waiting Queue Menu----\n";
        cout << "1. Add Patient to Queue\n";
        cout << "2. Call Next Patient\n";
        cout << "3. Show First Patient\n";
        cout << "4. Display All Patients in Queue\n";
        cout << "5. Remove Patient from Queue\n";
        cout << "6. Queue Size\n";
        cout << "0. Back to Main Menu\n";
        choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1:
                addToQueue();
                break;
            case 2:
                callNextPatient();
                break;
            case 3:
                waitingQueue.front();
                break;
            case 4:
                waitingQueue.display();
                break;
            case 5:
                removeFromQueue();
                break;
            case 6:
                cout << "Queue Size: " << waitingQueue.size() << endl;
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);
}

void toolsMenu() {
    int choice ;
    do 
    {
        cout << "\n===== Search & Sort Menu=====\n";
        cout << "1. Linear Search by ID\n";
        cout << "2. Sort patients by ID (Bubble Sort)\n";
        cout << "0. Back to Main Menu\n";
        choice = readInt("Enter your choice: ");
        switch (choice) 
        {
            case 1:
              linearSearch(patients, patientCount, readInt("Patient ID: "));
              break;
            case 2:
              bubbleSort(patients, patientCount);
              break;
            case 0:
              break;
            default: cout <<  "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);
}

int main(){
    int choice;
    do
    {
        cout << "\n===== Physical Therapy Session Tracker =====\n";
        cout << "1. Patients\n";
        cout << "2. Therapy plans\n";
        cout << "3. Sessions and Adjustments\n";
        cout << "4. Waiting Queue\n";
        cout << "5. Search & Sort\n";
        cout << "0. Exit\n";
        choice = readInt("Enter your choice: ");
        switch (choice)
        {
            case 1:
              patientsMenu();
              break;
            case 2:
              plansMenu();
              break;
            case 3:
              sessionsMenu();
              break;
            case 4:
              queueMenu();
              break;
            case 5: 
              toolsMenu();
              break;
            case 0:
              cout << "Goodbye!\n"; 
              break;
            default: cout << "Invalid choice!\n";            
        }
    } while (choice != 0);

    return 0;
}
