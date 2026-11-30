#include <iostream>
#include <string>
using namespace std;

class Vehicle {
public:
    string regNumber;
    string ownerName;
    string vehicleType;

    // Parameterized Constructor
    Vehicle(string reg, string owner, string type) {
        regNumber = reg;
        ownerName = owner;
        vehicleType = type;
    }

    void displayDetails() {
        cout << "Registration No: " << regNumber << endl;
        cout << "Owner Name     : " << ownerName << endl;
        cout << "Vehicle Type   : " << vehicleType << endl;
        cout << "---------------------------" << endl;
    }
};

int main() {
    // Registering vehicles using the parameterized constructor
    Vehicle v1("MH-31-AB-1234", "Rahul Sharma", "Car");
    Vehicle v2("MH-31-XY-9876", "Priya Verma", "Bike");

    v1.displayDetails();
    v2.displayDetails();

    return 0;
}