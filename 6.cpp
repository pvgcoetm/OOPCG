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