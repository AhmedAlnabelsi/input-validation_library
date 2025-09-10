/**
 * @file date_library.h
 * @brief A simple date library for C++.
 * @version 0.1
 * @date 2025-09-09
 */
#pragma once

#include <string>
#include <iostream>
#include <ctime>
#include <iomanip>

using namespace std;

/**
 * @class date
 * @brief Represents a date and provides functions for date calculations.
 */
class date
{
private:
    short _day;   ///< Day of the month (1-31)
    short _month; ///< Month of the year (1-12)
    int _year;    ///< Year

public:
    /**
     * @brief Construct a new date object from a string.
     * @param date_string The date in "dd/mm/yyyy" format.
     */
    date(string date_string)
    {
        string d;
        string m;
        string y;

        // This assumes a fixed "dd/mm/yyyy" format.
        // A more robust implementation would use a dedicated parsing function
        // that can handle different formats and delimiters.
        for (int i = 0; i < date_string.length(); i++)
        {
            if (i < 2)
            {
                d = d + date_string[i];
            }
            else if (i > 2 && i < 5)
            {
                m = m + date_string[i];
            }
            else if (i > 5)
            {
                y = y + date_string[i];
            }
        }
        _day = stoi(d);
        _month = stoi(m);
        _year = stoi(y);
    }

    /**
     * @brief Construct a new date object from a year and number of days.
     * @param year The year.
     * @param days The number of days into the year.
     */
    date(int year, int days)
    {
        // This is a simplified conversion and may not be accurate.
        // It assumes every month has 30 days.
        _day = days % 30;
        _month = days / 30;
        _year = year;
    }

    /**
     * @brief Construct a new date object with the current system date.
     */
    date()
    {
        time_t now = time(0);
        tm *localTime = localtime(&now);
        _year = localTime->tm_year + 1900;
        _month = localTime->tm_mon + 1;
        _day = localTime->tm_mday;
    }

    /**
     * @brief Construct a new date object from day, month, and year.
     * @param day The day of the month.
     * @param month The month of the year.
     * @param year The year.
     */
    date(short day, short month, int year)
    {
        _day = day;
        _month = month;
        _year = year;
    }

    short get_day() 
    { return _day; }

    short get_month() 
    { return _month; }

    int get_year() 
    { return _year; }

    /**
     * @brief Checks if a given year is a leap year.
     * @param year The year to check.
     * @return True if the year is a leap year, false otherwise.
     */
    static bool is_leap_year(int year)
    {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    /**
     * @brief Checks if the date's year is a leap year.
     * @return True if the year is a leap year, false otherwise.
     */
    bool is_leap_year()
    {
        return is_leap_year(_year);
    }

    /**
     * @brief Validates a given date.
     * @param day The day of the month.
     * @param month The month of the year.
     * @param year The year.
     * @return True if the date is valid, false otherwise.
     */
    static bool is_valid(short day, short month, int year)
    {
        if (year < 0 || month < 1 || month > 12 || day < 1 || day > 31)
        {
            return false;
        }

        if (month == 2)
        {
            if (is_leap_year(year))
            {
                return day <= 29;
            }
            else
            {
                return day <= 28;
            }
        }

        if (month == 4 || month == 6 || month == 9 || month == 11)
        {
            return day <= 30;
        }

        return true;
    }

    /**
     * @brief Validates the current date object.
     * @return True if the date is valid, false otherwise.
     */
    bool is_valid()
    {
        return is_valid(_day, _month, _year);
    }

    /**
     * @brief Displays a date in "dd/mm/yyyy" format.
     * @param day The day of the month.
     * @param month The month of the year.
     * @param year The year.
     */
    static void display_date(short day, short month, int year)
    {
        if (is_valid(day, month, year))
        {
            cout << day << "/" << month << "/" << year << endl;
        }
        else
        {
            cerr << "Invalid date" << endl;
        }
    }

    /**
     * @brief Displays the current date object in "dd/mm/yyyy" format.
     */
    void display_date()
    {
        display_date(_day, _month, _year);
    }

    /**
     * @brief Gets the number of days in a given month of a given year.
     * @param month The month of the year.
     * @param year The year.
     * @return The number of days in the month.
     */
    static int get_days_in_month(short month, int year)
    {
        if (month < 1 || month > 12)
        {
            cerr << "Invalid month" << endl;
            return -1;
        }

        if (month == 2)
        {
            return is_leap_year(year) ? 29 : 28;
        }

        if (month == 4 || month == 6 || month == 9 || month == 11)
        {
            return 30;
        }

        return 31;
    }

    /**
     * @brief Gets the number of days in the month of the current date object.
     * @return The number of days in the month.
     */
    int get_days_in_month()
    {
        return get_days_in_month(_month, _year);
    }

    /**
     * @brief Gets the first day of the week for a given month and year.
     * @param month The month of the year.
     * @param year The year.
     * @return The first day of the week (0 for Sunday, 1 for Monday, etc.).
     */
    static int get_first_day_of_month(short month, int year)
    {
        if (month < 1 || month > 12)
        {
            cerr << "Invalid month" << endl;
            return -1;
        }

        struct tm timeinfo = {0};
        timeinfo.tm_year = year - 1900;
        timeinfo.tm_mon = month - 1;
        timeinfo.tm_mday = 1;
        mktime(&timeinfo);
        return timeinfo.tm_wday;
    }

    /**
     * @brief Gets the first day of the week for the month of the current date object.
     * @return The first day of the week (0 for Sunday, 1 for Monday, etc.).
     */
    int get_first_day_of_month()
    {
        return get_first_day_of_month(_month, _year);
    }

    /**
     * @brief Prints the calendar for a given month and year.
     * @param month The month of the year.
     * @param year The year.
     */
    static void print_month_calendar(short month, int year)
    {
        if (month < 1 || month > 12)
        {
            cerr << "Invalid month" << endl;
            return;
        }

        string month_names[12] = {"January", "February", "March", "April", "May", "June",
                                  "July", "August", "September", "October", "November", "December"};

        string day_names[7] = {"Su", "Mo", "Tu", "We", "Th", "Fr", "Sa"};

        int days_in_month = get_days_in_month(month, year);
        int first_day = get_first_day_of_month(month, year);

        cout << "\n\n  " << month_names[month - 1] << " " << year << endl;
        cout << "=====================" << endl;

        for (int i = 0; i < 7; i++)
        {
            cout << setw(4) << day_names[i];
        }
        cout << endl;

        int current_day = 1;
        for (int i = 0; i < first_day; i++)
        {
            cout << setw(4) << " ";
        }

        for (int i = first_day; i < 7; i++)
        {
            cout << setw(4) << current_day++;
        }
        cout << endl;

        while (current_day <= days_in_month)
        {
            for (int i = 0; i < 7 && current_day <= days_in_month; i++)
            {
                cout << setw(4) << current_day++;
            }
            cout << endl;
        }
    }

    /**
     * @brief Prints the calendar for the month of the current date object.
     */
    void print_month_calendar()
    {
        print_month_calendar(_month, _year);
    }

    /**
     * @brief Prints the calendar for a given year.
     * @param year The year.
     */
    static void print_year_calendar(int year)
    {
        cout << "===================================" << endl;
        cout << "         year calendar " << year << "         " << endl;
        cout << "===================================" << endl;

        for (int quarter = 0; quarter < 4; quarter++)
        {
            cout << "\n\n═══════════════ quarter " << (quarter + 1) << " ═══════════════" << endl;

            for (int monthInQuarter = 0; monthInQuarter < 3; monthInQuarter++)
            {
                int month = quarter * 3 + monthInQuarter + 1;
                print_month_calendar(month, year);
                cout << endl;
            }
        }
    }

    /**
     * @brief Prints the calendar for the year of the current date object.
     */
    void print_year_calendar()
    {
        print_year_calendar(_year);
    }

    /**
     * @brief Calculates the age in days from a given birth date to the current date.
     * @param day The day of birth.
     * @param month The month of birth.
     * @param year The year of birth.
     * @return The age in days.
     */
    static int age_in_days(short day, short month, int year)
    {
        date birth_date(day, month, year);
        date current_date;

        int days = 0;

        // This is a simplified calculation and has inaccuracies.
        // A more accurate implementation would use a library that handles date differences correctly.
        for (int y = birth_date._year; y < current_date._year; y++)
        {
            if (is_leap_year(y))
            {
                days = days + 366;
            }
            else
            {
                days = days + 365;
            }
        }

        for (int m = 1; m < current_date._month; m++)
        {
            days = days + birth_date.get_days_in_month();
        }

        days = days + current_date._day;

        for (int m = 1; m < birth_date._month; m++)
        {
            days = days - birth_date.get_days_in_month();
        }

        days = days - birth_date._day;

        return days;
    }

    /**
     * @brief Calculates the age in days of the current date object from the current date.
     * @return The age in days.
     */
    int age_in_days()
    {
        return age_in_days(_day, _month, _year);
    }

    /**
     * @brief Calculates the age in years from a given birth date.
     * @param day The day of birth.
     * @param month The month of birth.
     * @param year The year of birth.
     * @return The age in years.
     */
    static int age_in_years(short day, short month, int year)
    {
        // This is a simplified calculation.
        return age_in_days(day, month, year) / 365;
    }

    /**
     * @brief Calculates the age in years of the current date object.
     * @return The age in years.
     */
    int age_in_years()
    {
        return age_in_years(_day, _month, _year);
    }

    /**
     * @brief Calculates the age in months from a given birth date.
     * @param day The day of birth.
     * @param month The month of birth.
     * @param year The year of birth.
     * @return The age in months.
     */
    static int age_in_months(short day, short month, int year)
    {
        // This is a simplified calculation.
        return age_in_days(day, month, year) / 30;
    }

    /**
     * @brief Calculates the age in months of the current date object.
     * @return The age in months.
     */
    int age_in_months()
    {
        return age_in_months(_day, _month, _year);
    }

    /**
     * @brief Compares two dates to find the smaller one.
     * @param day1 The day of the first date.
     * @param month1 The month of the first date.
     * @param year1 The year of the first date.
     * @param day2 The day of the second date.
     * @param month2 The month of the second date.
     * @param year2 The year of the second date.
     * @return 1 if the first date is smaller, 2 if the second date is smaller, 0 if they are equal.
     */
    static int the_smaller_date(short day1, short month1, int year1, short day2, short month2, int year2)
    {
        if (year1 < year2)
        {
            return 1;
        }
        else if (year1 > year2)
        {
            return 2;
        }
        else
        {
            if (month1 < month2)
            {
                return 1;
            }
            else if (month1 > month2)
            {
                return 2;
            }
            else
            {
                if (day1 < day2)
                {
                    return 1;
                }
                else if (day1 > day2)
                {
                    return 2;
                }
                else
                {
                    return 0;
                }
            }
        }
    }

    /**
     * @brief Compares the current date object with another date.
     * @param day The day of the other date.
     * @param month The month of the other date.
     * @param year The year of the other date.
     * @return 1 if the current date is smaller, 2 if the other date is smaller, 0 if they are equal.
     */
    int the_smaller_date(short day, short month, int year)
    {
        return the_smaller_date(_day, _month, _year, day, month, year);
    }

    /**
     * @brief Calculates the number of days elapsed in the year up to a given date.
     * @param day The day of the month.
     * @param month The month of the year.
     * @param year The year.
     * @return The number of days elapsed in the year.
     */
    static int the_days_in_this_year(short day, short month, int year)
    {
        date d(day, month, year);
        int days = 0;

        for (int m = 1; m < month; m++)
        {
            days = days + d.get_days_in_month(m, year);
        }

        days = days + day;

        return days;
    }

    /**
     * @brief Calculates the number of days elapsed in the year up to the current date object.
     * @return The number of days elapsed in the year.
     */
    int the_days_in_this_year()
    {
        return the_days_in_this_year(_day, _month, _year);
    }

};
