//Problem Statement - Vehicle Registration System using Parameterized Constructor 
// Name - Nachiket Bedekar    Class - SY IT B   Batch - S1  Roll no: 03(5044)  
#include<iostream> 
using namespace std; 
 
class Vehicle 
{ 	
private: 
    string registrationNumber; 
    string ownerName; 
    string vehicleType; 
 
public: 
 
    // Parameterized Constructor 
    Vehicle(string regNo, string owner, string type) {

        registrationNumber = regNo; 
        ownerName = owner; 
        vehicleType = type; 
    } 
 
    // Display Function 
    void display() 
    { 
        cout << "\nVehicle Details";
	cout << "\n------------------------"; 
        cout << "\nRegistration Number : " << registrationNumber; 
        cout << "\nOwner Name          : " << ownerName; 
        cout << "\nVehicle Type        : " << vehicleType; 
        cout << endl; 
    } 
}; 
 
int main() 
{ 
    Vehicle v1("MH12AB1234", "Rahul Patil", "Car"); 
 
    v1.display(); 
 
    return 0; 
}

//Output
/* Vehicle Details
------------------------
Registration Number : MH12AB1234
Owner Name          : Rahul Patil
Vehicle Type        : Car
*/
