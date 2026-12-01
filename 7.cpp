














































































/*
#include <iostream>
#include <string>
using namespace std;

// Level 1: Base Class
class Vehicle {
public:
    string brand;
    string model;

    void setVehicleDetails(string b, string m) {
        brand = b;
        model = m;
    }
};

// Level 2: Derived from Vehicle
class Car : public Vehicle {
public:
    int seatingCapacity;
    string fuelType;

    void setCarDetails(int seats, string fuel) {
        seatingCapacity = seats;
        fuelType = fuel;
    }
};

// Level 3: Derived from Car (Multilevel Inheritance)
class ElectricCar : public Car {
public:
    double batteryCapacity; // in kWh
    double chargingTime;    // in hours

    void setElectricDetails(double battery, double time) {
        batteryCapacity = battery;
        chargingTime = time;
    }

    void displayAllDetails() {
        // Accessing attributes from Vehicle, Car, and ElectricCar
        cout << "Brand            : " << brand << endl;
        cout << "Model            : " << model << endl;
        cout << "Seating Capacity : " << seatingCapacity << " seats" << endl;
        cout << "Fuel Type        : " << fuelType << endl;
        cout << "Battery Capacity : " << batteryCapacity << " kWh" << endl;
        cout << "Charging Time    : " << chargingTime << " hours" << endl;
    }
};

int main() {
    ElectricCar ev;

    // Using methods and properties inherited from all 3 levels
    ev.setVehicleDetails("Tata", "Nexon EV");
    ev.setCarDetails(5, "Electric");
    ev.setElectricDetails(40.5, 6.5);

    ev.displayAllDetails();

    return 0;
}
*/


/*
Start the program.
Include the iostream and string header files.
Create a base class named Vehicle.
Declare two data members: Brand and Model.
Define a function setVehicleDetails() to initialize the brand and model.
Create a derived class named Car that inherits from the Vehicle class.
Declare two data members: Seating Capacity and Fuel Type.
Define a function setCarDetails() to initialize the seating capacity and fuel type.
Create another derived class named ElectricCar that inherits from the Car class.
Declare two data members: Battery Capacity and Charging Time.
Define a function setElectricDetails() to initialize the battery capacity and charging time.
Define a function displayAllDetails() to display all vehicle details inherited from the three classes.
In the main() function, create an object of the ElectricCar class.
Call setVehicleDetails() to set the brand and model.
Call setCarDetails() to set the seating capacity and fuel type.
Call setElectricDetails() to set the battery capacity and charging time.
Call displayAllDetails() to display all the details.
Stop the program
*/