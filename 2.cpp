// Problem Statement : Employee Payroll System using Inheritance
// Name - Nachiket Bedekar
// Class - SY IT B
// Batch - S1
// Roll no: 03(5044)

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// Base Class
class Employee
{
protected:
    string empName;
    int empId;
    string address;
    string mailId;
    string mobileNo;
    double basicPay;

public:

    // Function to accept employee details
    void getEmployeeData()
    {
        cout << "Enter Employee Name : ";
        getline(cin, empName);

        cout << "Enter Employee ID : ";
        cin >> empId;

        cin.ignore();

        cout << "Enter Address : ";
        getline(cin, address);

        cout << "Enter Email ID : ";
        getline(cin, mailId);

        cout << "Enter Mobile Number : ";
        getline(cin, mobileNo);

        cout << "Enter Basic Pay : ";
        cin >> basicPay;
    }

    // Function to calculate and display salary
    void displaySalary(string designation)
    {
        double DA, HRA, PF, Other, Gross, Net;

        DA = basicPay * 0.95;
        HRA = basicPay * 0.10;
        PF = basicPay * 0.12;
        Other = basicPay * 0.002;

        Gross = basicPay + DA + HRA + Other;
        Net = Gross - PF;

        cout << "\n========================================";
        cout << "\n              SALARY SLIP";
        cout << "\n========================================";

        cout << "\nDesignation : " << designation;
        cout << "\nEmployee Name : " << empName;
        cout << "\nEmployee ID : " << empId;
        cout << "\nAddress : " << address;
        cout << "\nMail ID : " << mailId;
        cout << "\nMobile No : " << mobileNo;

        cout << fixed << setprecision(2);

        cout << "\n\nBasic Pay : " << basicPay;
        cout << "\nDA (95%) : " << DA;
        cout << "\nHRA (10%) : " << HRA;
        cout << "\nPF (12%) : " << PF;
        cout << "\nOther Allowance (0.2%) : " << Other;

        cout << "\n------------------------------";

        cout << "\nGross Salary : " << Gross;
        cout << "\nNet Salary : " << Net;

        cout << "\n========================================\n";
    }
};

// Derived Classes
class Programmer : public Employee
{
};

class TeamLead : public Employee
{
};

class AssistantProjectManager : public Employee
{
};

class ProjectManager : public Employee
{
};

int main()
{
    Programmer p;

    p.getEmployeeData();
    p.displaySalary("Programmer");

    return 0;
}

/*
OUTPUT:

Enter Employee Name : Nachiket
Enter Employee ID : 5044
Enter Address : Pune
Enter Email ID : 123@gmail.com
Enter Mobile Number : 7789087654
Enter Basic Pay : 100000

========================================
              SALARY SLIP
========================================
Designation : Programmer
Employee Name : Nachiket
Employee ID : 5044
Address : Pune
Mail ID : 123@gmail.com
Mobile No : 7789087654

Basic Pay : 100000.00
DA (95%) : 95000.00
HRA (10%) : 10000.00
PF (12%) : 12000.00
Other Allowance (0.2%) : 200.00
------------------------------
Gross Salary : 205200.00
Net Salary : 193200.00
========================================
*/

