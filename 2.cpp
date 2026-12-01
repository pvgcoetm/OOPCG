












































































/*
#include <iostream>
#include <string>
using namespace std;

// Base Class
class Employee {
public:
    string Emp_name, Address, Mail_id, Mobile_no;
    int Emp_id;

    void getEmployeeDetails() {
        cout << "Enter Employee ID   : ";
        cin >> Emp_id;
        cin.ignore();
        cout << "Enter Employee Name : ";
        getline(cin, Emp_name);
        cout << "Enter Address       : ";
        getline(cin, Address);
        cout << "Enter Mail ID       : ";
        getline(cin, Mail_id);
        cout << "Enter Mobile No     : ";
        getline(cin, Mobile_no);
    }

    void displayEmployeeDetails() {
        cout << "\n========== SALARY SLIP ==========\n";
        cout << "Employee ID   : " << Emp_id << endl;
        cout << "Name          : " << Emp_name << endl;
        cout << "Address       : " << Address << endl;
        cout << "Mail ID       : " << Mail_id << endl;
        cout << "Mobile No     : " << Mobile_no << endl;
    }

    void calculateAndPrintSlip(string designation, double basicPay) {
        double da = 0.95 * basicPay;              // 95% DA
        double hra = 0.10 * basicPay;             // 10% HRA
        double pf = 0.12 * basicPay;              // 12% PF
        double otherAllow = 0.002 * basicPay;     // 0.2% Other Allowances

        double grossSalary = basicPay + da + hra + otherAllow;
        double netSalary = grossSalary - pf;

        displayEmployeeDetails();
        cout << "Designation   : " << designation << endl;
        cout << "---------------------------------\n";
        cout << "Basic Pay     : " << basicPay << endl;
        cout << "DA (95%)      : " << da << endl;
        cout << "HRA (10%)     : " << hra << endl;
        cout << "Other (0.2%)  : " << otherAllow << endl;
        cout << "PF (12%)      : " << pf << endl;
        cout << "---------------------------------\n";
        cout << "Gross Salary  : " << grossSalary << endl;
        cout << "Net Salary    : " << netSalary << endl;
        cout << "=================================\n";
    }
};

// Derived Classes
class Programmer : public Employee {
public:
    double Basic_pay;
    void generatePaySlip() {
        getEmployeeDetails();
        cout << "Enter Basic Pay     : ";
        cin >> Basic_pay;
        calculateAndPrintSlip("Programmer", Basic_pay);
    }
};

class TeamLead : public Employee {
public:
    double Basic_pay;
    void generatePaySlip() {
        getEmployeeDetails();
        cout << "Enter Basic Pay     : ";
        cin >> Basic_pay;
        calculateAndPrintSlip("Team Lead", Basic_pay);
    }
};

class AssistantProjectManager : public Employee {
public:
    double Basic_pay;
    void generatePaySlip() {
        getEmployeeDetails();
        cout << "Enter Basic Pay     : ";
        cin >> Basic_pay;
        calculateAndPrintSlip("Assistant Project Manager", Basic_pay);
    }
};

class ProjectManager : public Employee {
public:
    double Basic_pay;
    void generatePaySlip() {
        getEmployeeDetails();
        cout << "Enter Basic Pay     : ";
        cin >> Basic_pay;
        calculateAndPrintSlip("Project Manager", Basic_pay);
    }
};

int main() {
    int choice;
    cout << "Select Designation:\n";
    cout << "1. Programmer\n2. Team Lead\n3. Assistant Project Manager\n4. Project Manager\n";
    cout << "Enter choice: ";
    cin >> choice;

    switch (choice) {
        case 1: {
            Programmer p;
            p.generatePaySlip();
            break;
        }
        case 2: {
            TeamLead tl;
            tl.generatePaySlip();
            break;
        }
        case 3: {
            AssistantProjectManager apm;
            apm.generatePaySlip();
            break;
        }
        case 4: {
            ProjectManager pm;
            pm.generatePaySlip();
            break;
        }
        default:
            cout << "Invalid choice!\n";
    }

    return 0;
}
*/













/*
Start the program.
Include the iostream and string header files.
Create a base class named Employee.
Declare employee details such as Employee ID, Name, Address, Mail ID and Mobile Number.
Define a function getEmployeeDetails() to accept employee details from the user.
Define a function displayEmployeeDetails() to display the employee details.
Define a function calculateAndPrintSlip() to calculate:
- DA = 95% of Basic Pay
- HRA = 10% of Basic Pay
- PF = 12% of Basic Pay
- Other Allowances = 0.2% of Basic Pay
- Gross Salary = Basic Pay + DA + HRA + Other Allowances
- Net Salary = Gross Salary − PF
Create four derived classes: Programmer, TeamLead, AssistantProjectManager and ProjectManager, inheriting from the Employee class.
Define a function generatePaySlip() in each derived class to accept Basic Pay and generate the salary slip according to the designation.
In the main() function, display the designation menu and accept the user's choice.
Use a switch statement to create the respective class object and call its generatePaySlip() function.
Display the employee details and calculated salary slip.
Stop the program.
*/