#ifndef PATIENT_H_INCLUDED
#define PATIENT_H_INCLUDED
#include <string>
using namespace std;
struct Patient {
    int id , age ;
    string name , condition ;
};
struct TherapyPlan {
    int planId , patientId , totalSessions , remainingSessions  ;
    string exerciseName , treatmentType , details ;
};
struct Adjustment {
int planId , patientId , oldRemaining , newRemaining ;
string sessionDate , changeDescription ;
};
#endif //PATIENT_H_INCLUDED