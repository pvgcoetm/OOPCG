











































































/*
#include <iostream>
using namespace std;
class Payment {
public:
    virtual void pay() {
        cout << "Payment";
    }
};
class CreditCard : public Payment {
public:
    void pay() override {
        cout << "Credit Card Payment";
    }
};
class UPI : public Payment {
public:
    void pay() override {
        cout << "UPI Payment";
    }
};
class NetBanking : public Payment {
public:
    void pay() override {
        cout << "Net Banking Payment";
    }
};
int main() {
    Payment *p;

    CreditCard c;
    UPI u;
    NetBanking n;

    int choice;

    cout << "1. Credit Card\n2. UPI\n3. Net Banking\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1)
        p = &c;
    else if (choice == 2)
        p = &u;
    else if (choice == 3)
        p = &n;
    else {
        cout << "Invalid Choice";
        return 0;
    }

    p->pay();

    return 0;
}
*/




/*
Start the program.
Include the iostream header file.
Create a base class named Payment.
Define a virtual function pay() to display the payment method.
Create three derived classes: CreditCard, UPI and NetBanking, inheriting from the Payment class.
Override the pay() function in each derived class to display its respective payment method.
In the main() function, declare a base class pointer Payment *p.
Create objects of CreditCard, UPI and NetBanking classes.
Display the payment options and accept the user's choice.
Use if-else statements to assign the selected object to the base class pointer.
If the choice is invalid, display an error message and stop the program.
Call p->pay() to execute the selected payment method at runtime.
Stop the program.
*/