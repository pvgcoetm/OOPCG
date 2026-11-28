/*Name - Nachiket Bedekar  Class - SY IT B   Batch - S1   Roll no - 5044 
Assignment no - 4 OOPCG */

#include <iostream>
using namespace std;

class Learner {
public:
    void attendClasses() {
        cout << "Student attends university classes." << endl;
    }

    void study() {
        cout << "Student studies academic subjects." << endl;
    }
};

class Participant {
public:
    void joinClub() {
        cout << "Student joins university clubs." << endl;
    }

    void attendEvent() {
        cout << "Student participates in university events." << endl;
    }
};

class Student : public Learner, public Participant {
};

int main() {
    Student s;

    s.attendClasses();
    s.study();
    s.joinClub();
    s.attendEvent();

    return 0;
}

/* 
OUTPUT : 
Student attends university classes.
Student studies academic subjects.
Student joins university clubs.
Student participates in university events.
*/