#include <iostream>
#include <string>
using namespace std;

class Learner {
public:
    void attendClasses() {
    cout << "Student is attending classes." << endl;
    }

    void study() {
        cout << "Student is studying." << endl;
    }
};

class Participant {
public:
    void joinClub() {
        cout <<" joined a university club." << endl;
    }

    void attendEvent() {
        cout <<" is participating in an event." << endl;
    }
};

// Student implementing both interfaces
class Student : public Learner, public Participant {
public:


};

int main() {

    Student s;
    s.attendClasses();
    s.study();

    // Behaviours from Participant
    s.joinClub();
    s.attendEvent();

    return 0;
}