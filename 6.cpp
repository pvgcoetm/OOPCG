





























































































/*
#include <iostream>
using namespace std;
class InterestCalculator {
public:
    double calculateInterest(double principal, double rate, double time) {
        return (principal * rate * time) / 100.0;
    }
    double calculateInterest(double principal, double rate) {
        return (principal * rate * 1.0) / 100.0;
    }
    double calculateInterest(double principal) {
        return (principal * 5.0 * 1.0) / 100.0;
    }
};
int main() {
    InterestCalculator calc;
    cout << "Interest (P, R, T) : " << calc.calculateInterest(10000, 7.5, 3) << endl;
    cout << "Interest (P, R)    : " << calc.calculateInterest(10000, 7.5) << endl;
    cout << "Interest (P only)  : " << calc.calculateInterest(10000) << endl;
    return 0;
}
*/


/*
Start the program.
Include the iostream header file.
Create a class named InterestCalculator.
Define the first function calculateInterest() with three parameters: Principal, Rate and Time.
Calculate interest using the formula: Interest = (Principal × Rate × Time) / 100.
Define the second calculateInterest() function with two parameters: Principal and Rate. Assume Time = 1 year.
Define the third calculateInterest() function with one parameter: Principal. Assume Rate = 5% and Time = 1 year.
In the main() function, create an object of the InterestCalculator class.
Call the first function by passing Principal, Rate and Time.
Call the second function by passing Principal and Rate.
Call the third function by passing only Principal.
Display the calculated interest for all three cases.
Stop the program.
*/