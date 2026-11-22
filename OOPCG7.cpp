/* Name - Nachiket Bedekar Roll no 5044 CRN 25113044 */
// Assignment 7

#include <iostream>
#include <string>
using namespace std;

class Vehicle {
protected:
    string brand;
    string model;

public:
    Vehicle(string b, string m) {
        brand = b;
        model = m;
    }

    void displayVehicle() {
        cout << "Brand: " << brand << endl;
        cout << "Model: " << model << endl;
    }
};


class Car : public Vehicle {
protected:
    int seatingCapacity;
    string fuelType;

public:
    Car(string b, string m, int seats, string fuel) : Vehicle(b, m) {
        seatingCapacity = seats;
        fuelType = fuel;
    }

    void displayCar() {
        cout << "Seating Capacity: " << seatingCapacity << endl;
        cout << "Fuel Type: " << fuelType << endl;
    }
};

// Derived class
class ElectricCar : public Car {
private:
    double batteryCapacity;   
    double chargingTime;     

public:
    ElectricCar(string b, string m, int seats, double battery, double charge)
        : Car(b, m, seats, "Electric") {
        batteryCapacity = battery;
        chargingTime = charge;
    }

    void displayElectricCar() {
        cout << "Battery Capacity: " << batteryCapacity << " kWh" << endl;
        cout << "Charging Time: " << chargingTime << " hours" << endl;
    }

    // Uses members of Vehicle and Car directly
    void displayAll() {
        cout << "Brand: " << brand << endl;
        cout << "Model: " << model << endl;
        cout << "Seating Capacity: " << seatingCapacity << endl;
        cout << "Fuel Type: " << fuelType << endl;
        cout << "Battery Capacity: " << batteryCapacity << " kWh" << endl;
        cout << "Charging Time: " << chargingTime << " hours" << endl;
    }
};

int main() {

    ElectricCar ec("Tata", "Nexon EV", 5, 40.5, 6);

    cout << "Details using inherited functions:" << endl;
    ec.displayVehicle();        // from Vehicle
    ec.displayCar();            // from Car
    ec.displayElectricCar();    // from ElectricCar

    cout << endl;
    cout << "Details accessed directly inside ElectricCar (displayAll):" << endl;
    ec.displayAll();

    return 0;
}

/*
Details using inherited functions:
Brand: Tata
Model: Nexon EV
Seating Capacity: 5
Fuel Type: Electric
Battery Capacity: 40.5 kWh
Charging Time: 6 hours

Details accessed directly inside ElectricCar (displayAll):
Brand: Tata
Model: Nexon EV
Seating Capacity: 5
Fuel Type: Electric
Battery Capacity: 40.5 kWh
Charging Time: 6 hours
*/