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