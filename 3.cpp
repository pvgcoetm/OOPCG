































































/*
#include <iostream>
#include <string>
using namespace std;

// Base Class
class Publication {
public:
    string title;
    double price;
    int copies;
    static double totalSales; // Tracks combined sales of all publications

    Publication(string t, double p, int c) {
        title = t;
        price = p;
        copies = c;
    }

    // Virtual function for Run-Time Polymorphism
    virtual void saleCopy(int qty) {
        if (qty <= copies) {
            copies -= qty;
            double saleAmount = qty * price;
            totalSales += saleAmount;
            cout << "Sold " << qty << " copies of '" << title << "' | Amount: " << saleAmount << endl;
        } else {
            cout << "Insufficient stock for '" << title << "'!" << endl;
        }
    }
};

double Publication::totalSales = 0;

// Derived Class 1: Book
class Book : public Publication {
public:
    string author;

    Book(string t, double p, int c, string a) : Publication(t, p, c) {
        author = a;
    }

    void orderCopies(int qty) {
        copies += qty;
        cout << "Ordered " << qty << " copies of Book '" << title << "' by " << author
             << ". New stock: " << copies << endl;
    }

    void saleCopy(int qty) override {
        if (qty <= copies) {
            copies -= qty;
            double saleAmount = qty * price;
            totalSales += saleAmount;
            cout << "[Book Sale] '" << title << "' (" << author << ") x " << qty
                 << " = " << saleAmount << endl;
        } else {
            cout << "Insufficient Book stock!" << endl;
        }
    }
};

// Derived Class 2: Magazine
class Magazine : public Publication {
public:
    int orderQty;

    Magazine(string t, double p, int c, int oQty) : Publication(t, p, c) {
        orderQty = oQty;
    }

    void receiveIssue() {
        copies += orderQty;
        cout << "Received new issue of Magazine '" << title << "' (" << orderQty
             << " copies). New stock: " << copies << endl;
    }

    void saleCopy(int qty) override {
        if (qty <= copies) {
            copies -= qty;
            double saleAmount = qty * price;
            totalSales += saleAmount;
            cout << "[Magazine Sale] '" << title << "' x " << qty
                 << " = " << saleAmount << endl;
        } else {
            cout << "Insufficient Magazine stock!" << endl;
        }
    }
};

int main() {
    Book b1("Clean Code", 500.0, 10, "Robert Martin");
    Magazine m1("Tech Today", 150.0, 20, 15);

    // Ordering copies & receiving issue
    b1.orderCopies(5);      // Stock becomes 15
    m1.receiveIssue();      // Stock becomes 35

    cout << "\n--- Processing Sales (Run-Time Polymorphism) ---\n";
    Publication* pub;       // Base class pointer

    pub = &b1;
    pub->saleCopy(4);       // Calls Book::saleCopy() at runtime

    pub = &m1;
    pub->saleCopy(6);       // Calls Magazine::saleCopy() at runtime

    cout << "\nTotal Publication Sales: " << Publication::totalSales << endl;

    return 0;
}





/*
Start the program.
Include the iostream and string header files.
Create a base class named Publication.
Declare data members: Title, Price, Copies and a static variable totalSales.
Define a parameterized constructor to initialize the publication details.
Define a virtual function saleCopy() to sell copies, update stock and calculate total sales.
Create a derived class Book inheriting from Publication.
Declare the Author name and define a constructor to initialize book details.
Define orderCopies() to increase the book stock.
Override the saleCopy() function to sell books and update total sales.
Create another derived class Magazine inheriting from Publication.
Define receiveIssue() to increase magazine stock.
Override the saleCopy() function to sell magazines and update total sales.
In the main() function, create objects of Book and Magazine.
Order additional book copies and receive new magazine issues.
Create a base class pointer Publication*.
Assign the Book object to the base class pointer and call saleCopy().
Assign the Magazine object to the base class pointer and call saleCopy().
Display the total sales of all publications.
Stop the program.

*/