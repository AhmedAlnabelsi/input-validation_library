/**
 * @file input_and_validation_library.cpp
 * @brief This file contains the implementation of the input_validation class.
 */

#include <iostream>
#include <limits>
#include "date_library.h"

using namespace std;

/**
 * @brief A class for input validation. 
 * 
 * This class provides static methods for validating different types of input.
 */
class input_validation
{
    public:
        /**
         * @brief Checks if a number is within a given range.
         * 
         * @param number The number to check.
         * @param min The minimum value of the range.
         * @param max The maximum value of the range.
         * @return true if the number is within the range, false otherwise.
         */
        static bool is_number_between(int number, int min, int max)
        {
            return (number >= min && number <= max);
        }

        /**
         * @brief Checks if a number is within a given range.
         * 
         * @param number The number to check.
         * @param min The minimum value of the range.
         * @param max The maximum value of the range.
         * @return true if the number is within the range, false otherwise.
         */
        static bool is_number_between(double number, double min, double max)
        {
            return (number >= min && number <= max);
        }

        /**
         * @brief Checks if a date is within a given range.
         * 
         * @param d The date to check.
         * @param min The minimum date of the range.
         * @param max The maximum date of the range.
         * @return true if the date is within the range, false otherwise.
         */
        static bool is_date_between(date d, date min, date max)
        {
            // Important: This check ensures that the min date is actually smaller than the max date.
            if (min.the_smaller_date(max.get_day(), max.get_month(), max.get_year()) != 1)
            {
                cerr << "Invalid range: min date is not smaller than max date." << endl;
                return false;
            }
            else
            {
                if (min.the_smaller_date(d.get_day(), d.get_month(), d.get_year()) == 1 &&
                    d.the_smaller_date(max.get_day(), max.get_month(), max.get_year()) == 1)
                {
                    return true;
                }
                else
                {
                    return false;
                }
            }
        }

        /**
         * @brief Reads an integer from the user.
         * 
         * This function will keep asking the user for an integer until a valid one is entered.
         * @param number A reference to the variable where the integer will be stored.
         */
        static void read_int(int & number)
        {
            cout << "Enter an integer: ";
            while (!(cin >> number))
            {
                // Important: This is a crucial step to handle invalid input. 
                // cin.clear() resets the error flags of the stream.
                cin.clear();
                // cin.ignore() discards the rest of the line, so we don't get into an infinite loop.
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cerr << "Invalid input. Please enter an integer: ";
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        
        /**
         * @brief Reads a double from the user.
         * 
         * This function will keep asking the user for a double until a valid one is entered.
         * @param number A reference to the variable where the double will be stored.
         */
        static void read_double(double & number)
        {
            cout << "Enter a double: ";
            while (!(cin >> number))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cerr << "Invalid input. Please enter a double: ";
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        /**
         * @brief Reads an integer from the user within a given range.
         * 
         * This function will keep asking the user for an integer until a valid one within the specified range is entered.
         * @param number A reference to the variable where the integer will be stored.
         * @param min The minimum value of the range.
         * @param max The maximum value of the range.
         */
        static void read_int_between(int & number, int min, int max)
        {
            cout << "Enter an integer between " << min << " and " << max << ": ";
            read_int(number);
            while (!is_number_between(number, min, max))
            {
                cerr << "Invalid input. Please enter an integer between " << min << " and " << max << ": ";
                read_int(number);
            }
        }

        /**
         * @brief Reads a double from the user within a given range.
         * 
         * This function will keep asking the user for a double until a valid one within the specified range is entered.
         * @param number A reference to the variable where the double will be stored.
         * @param min The minimum value of the range.
         * @param max The maximum value of the range.
         */
        static void read_double_between(double & number, double min, double max)
        {
            cout << "Enter a double between " << min << " and " << max << ": ";
            read_double(number);
            while (!is_number_between(number, min, max))
            {
                cerr << "Invalid input. Please enter a double between " << min << " and " << max << ": ";
                read_double(number);
            }
        }

        /**
         * @brief Checks if a date is valid.
         * 
         * @param d The date to check.
         * @return true if the date is valid, false otherwise.
         */
        static bool is_valid_date(date d)
        {
            return d.is_valid();
        }
};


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