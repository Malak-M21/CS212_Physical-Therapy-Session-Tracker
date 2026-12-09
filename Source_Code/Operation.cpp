#include <iostream>
#include "Operation.h"
using namespace std;

void linearSearch(Patient p[], int n, int id) {
    if (n <= 0) {
        cout << "No patients available." << endl;
        return;
    }
    for (int i = 0; i < n; i++) {
        if (p[i].id == id) {
            cout << "Patient found: " << endl;
            cout << "ID: " << p[i].id << endl;
            cout << "Name: " << p[i].name << endl;
            cout << "Age: " << p[i].age << endl;
            cout << "Condition: " << p[i].condition << endl;
            return;
        }
    }
    cout << "Patient not found." << endl;
}  

void bubbleSort(Patient p[], int n) {
    if (n <= 0) {
        cout << "No patients available to sort." << endl;
        return;
    }
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].id > p[j + 1].id) {
                Patient temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
    cout << "\n----Patients Sorted----\n" << endl;
    for (int i = 0; i < n; i++) {
        cout << p[i].id << " - " << p[i].name << endl;
    }
}
    