#include <iostream>
#include "date_library.h"
#include "input_and_validation_library.h"

using namespace std;

int main()
{
    int number;
    double number2;
    date d1(29, 2, 2020); // Leap year
    date d2(1, 1, 2021);  // Not a leap year
    date d3(31, 4, 2021); // Invalid date
    input_validation::read_int_between(number, 1, 10);
    cout << "You entered: " << number << endl;
    input_validation::read_double_between(number2, 1.0, 10.0);
    cout << "You entered: " << number2 << endl;
    cout << "Date 1 is valid: " << (input_validation::is_valid_date(d1) ? "Yes" : "No") << endl;
    cout << "Date 2 is valid: " << (input_validation::is_valid_date(d2) ? "Yes" : "No") << endl;
    cout << "Date 3 is valid: " << (input_validation::is_valid_date(d3) ? "Yes" : "No") << endl;
    cout << "Date 1 is between Date 2 and Date 3: " 
         << (input_validation::is_date_between(d1, d2, d3) ? "Yes" : "No") << endl;
    input_validation::read_int(number);
    cout << "You entered: " << number << endl;
    input_validation::read_double(number2);
    cout << "You entered: " << number2 << endl;
    return 0;
}