    #include<iostream> 
using namespace std;  
class Vehicle 
{ 	
private: 
    string registrationNumber; 
    string ownerName; 
    string vehicleType;  
public: 
    Vehicle(string regNo, string owner, string type) {
        registrationNumber = regNo; 
        ownerName = owner; 
        vehicleType = type; 
    } 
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
