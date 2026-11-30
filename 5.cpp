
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
