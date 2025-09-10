# Input and Validation Library

A simple C++ library for input validation and date manipulation.

## Features

### Input Validation

- **Read Integers and Doubles**: Safely read integers and doubles from the standard input, with automatic recovery from invalid input.
- **Ranged Input**: Read integers and doubles within a specified minimum and maximum range.
- **Number Checking**: Check if a given integer or double is within a specified range.
- **Date Validation**: Check if a `date` object represents a valid calendar date.
- **Date Range Checking**: Check if a given `date` is within a specified date range.

### Date Library

- **Date Representation**: A `date` class to represent and manipulate calendar dates.
- **Date Creation**: Create `date` objects from:
    - Day, month, and year.
    - A string in "dd/mm/yyyy" format.
    - The current system date.
- **Date Information**:
    - Check for leap years.
    - Get the number of days in a specific month.
    - Get the day of the week for the first day of a month.
- **Date Comparison**: Compare two dates to see which one is earlier.
- **Age Calculation**: Calculate age in years, months, or days from a birth date.
- **Calendar Generation**:
    - Print a calendar for a specific month and year.
    - Print a full calendar for a specific year.

## How to Use

1.  **Include the Headers**:
    Include `input_and_validation_library.h` in your C++ source file. This will also include `date_library.h`.

    ```cpp
    #include "input_and_validation_library.h"
    ```

2.  **Use the Static Methods**:
    All methods in the `input_validation` class are static, so you can call them directly without creating an instance of the class.

    ```cpp
    #include "input_and_validation_library.h"
    #include <iostream>

    int main() {
        int age;
        input_validation::read_int_between(age, 18, 99);
        std::cout << "Your age is: " << age << std::endl;

        date today;
        std::cout << "Today's date is: ";
        today.display_date();

        return 0;
    }
    ```

## API Reference

### `input_validation` Class

- `static bool is_number_between(int number, int min, int max)`
- `static bool is_number_between(double number, double min, double max)`
- `static bool is_date_between(date d, date min, date max)`
- `static void read_int(int &number)`
- `static void read_double(double &number)`
- `static void read_int_between(int &number, int min, int max)`
- `static void read_double_between(double &number, double min, double max)`
- `static bool is_valid_date(date d)`

### `date` Class

- `date()`
- `date(short day, short month, int year)`
- `date(std::string date_string)`
- `short get_day()`
- `short get_month()`
- `int get_year()`
- `bool is_leap_year()`
- `static bool is_leap_year(int year)`
- `bool is_valid()`
- `static bool is_valid(short day, short month, int year)`
- `void display_date()`
- `static void display_date(short day, short month, int year)`
- `int get_days_in_month()`
- `static int get_days_in_month(short month, int year)`
- `void print_month_calendar()`
- `static void print_month_calendar(short month, int year)`
- `void print_year_calendar()`
- `static void print_year_calendar(int year)`
- `int age_in_days()`
- `static int age_in_days(short day, short month, int year)`
- `int age_in_years()`
- `static int age_in_years(short day, short month, int year)`
- `int age_in_months()`
- `static int age_in_months(short day, short month, int year)`
- `int the_smaller_date(short day, short month, int year)`
- `static int the_smaller_date(short day1, short month1, int year1, short day2, short month2, int year2)`

## Building

You can compile the code using a C++ compiler like g++.

```bash
g++ your_main_file.cpp input_and_validation_library.cpp -o your_program
```

## Contributing

Contributions are welcome! Please feel free to submit a pull request or open an issue if you find any bugs or have suggestions for improvements.

## License

This project has no license your free to edit and distrubute.


