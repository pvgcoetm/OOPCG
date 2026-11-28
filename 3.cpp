//Problem Statement - Publication, Book and Magazine using Run-Time Polymorphism
//Name - Nachiket Bedekar    Class - SY IT B   Batch - S1  Roll no: 03(5044)
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// Base Class
class Publication
{
protected:
    string title;
    float price;
    int copies;

public:

    void getData()
    {
        cout << "Enter Title : ";
        getline(cin >> ws, title);

        cout << "Enter Price : ";
        cin >> price;

        cout << "Enter Number of Copies : ";
        cin >> copies;
    }

    // Virtual Function
    virtual void saleCopy()
    {
        float total = price * copies;

        cout << "\nPublication Sales = " << total << endl;
    }
};

// Derived Class Book
class Book : public Publication
{
private:
    string author;

public:

    void orderCopies()
    {
        cout << "\nEnter Author Name : ";
        getline(cin >> ws, author);
    }

    void saleCopy() override
    {
        float total = price * copies;

        cout << "\n------ BOOK DETAILS ------";
        cout << "\nTitle : " << title;
        cout << "\nAuthor : " << author;
        cout << fixed << setprecision(2);
        cout << "\nPrice : " << price;
        cout << "\nCopies Sold : " << copies;
        cout << "\nTotal Book Sales : " << total << endl;
    }
};

// Derived Class Magazine
class Magazine : public Publication
{
private:
    int orderQty;

public:

    void receiveIssue()
    {
        cout << "\nEnter Order Quantity : ";
        cin >> orderQty;
    }

    void saleCopy() override
    {
        float total = price * copies;

        cout << "\n------ MAGAZINE DETAILS ------";
        cout << "\nTitle : " << title;
        cout << fixed << setprecision(2);
        cout << "\nPrice : " << price;
        cout << "\nCopies Sold : " << copies;
        cout << "\nIssue Quantity : " << orderQty;
        cout << "\nTotal Magazine Sales : " << total << endl;
    }
};

int main()
{
    Publication *p;

    // Book
    Book b;

    cout << "\nBOOK INFORMATION\n";

    b.getData();
    b.orderCopies();

    p = &b;
    p->saleCopy();

    // Magazine
    Magazine m;

    cout << "\n\nMAGAZINE INFORMATION\n";

    m.getData();
    m.receiveIssue();

    p = &m;
    p->saleCopy();

    return 0;
}

/*
OUTPUT:

BOOK INFORMATION

Enter Title : C++ Programming
Enter Price : 500
Enter Number of Copies : 10

Enter Author Name : Bjarne Stroustrup

------ BOOK DETAILS ------
Title : C++ Programming
Author : Bjarne Stroustrup
Price : 500.00
Copies Sold : 10
Total Book Sales : 5000.00


MAGAZINE INFORMATION

Enter Title : Technology Today
Enter Price : 150
Enter Number of Copies : 20

Enter Order Quantity : 25

------ MAGAZINE DETAILS ------
Title : Technology Today
Price : 150.00
Copies Sold : 20
Issue Quantity : 25
Total Magazine Sales : 3000.00
*/