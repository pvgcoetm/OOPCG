/* Name - Nachiket Bedekar  Class - SY IT B  Roll no - 5044    Batch S1
OOPCG Assignment no . 5 */
#include <iostream>
using namespace std;

// Parent class
class Payment {
public:
    virtual void pay() {
        cout << "General payment method" << endl;
    }
};

// Child class 1
class CreditCard : public Payment {
public:
    void pay() override {
        cout << "Payment made using Credit Card" << endl;
    }
};

// Child class 2
class UPI : public Payment {
public:
    void pay() override {
        cout << "Payment made using UPI" << endl;
    }
};

// Child class 3
class NetBanking : public Payment {
public:
    void pay() override {
        cout << "Payment made using Net Banking" << endl;
    }
};

int main() {
    Payment *payment;
    int choice;

    cout << "Select Payment Method:" << endl;
    cout << "1. Credit Card" << endl;
    cout << "2. UPI" << endl;
    cout << "3. Net Banking" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    if (choice == 1) {
        payment = new CreditCard();
    }
    else if (choice == 2) {
        payment = new UPI();
    }
    else if (choice == 3) {
        payment = new NetBanking();
    }
    else {
        cout << "Invalid choice" << endl;
        return 0;
    }

    payment->pay();

    delete payment;

    return 0;
}

//OUTPUTS
/*Select Payment Method:
1. Credit Card
2. UPI
3. Net Banking
Enter your choice: 1
Payment made using Credit Card
*/

/*
Select Payment Method:
1. Credit Card
2. UPI
3. Net Banking
Enter your choice: 2
Payment made using UPI
*/

/*
Select Payment Method:
1. Credit Card
2. UPI
3. Net Banking
Enter your choice: 3
Payment made using Net Banking
*/