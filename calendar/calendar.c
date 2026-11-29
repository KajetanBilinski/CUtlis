#include "calendar.h"

bool isLeapYear(int year)
{
    // Julian
    if (year < 1582)
        return (year % 4 == 0);

    // Gregorian
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int getDaysInMonth(int year, int month)
{
    int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    if (month == 2 && isLeapYear(year))
        return 29;

    return days[month - 1];
}

// using Sakamoto algorithm and Julian calendar algorithm
int getWeekDay(int year, int month, int day)
{
    static int t[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
    bool isJulian = year < 1582 || (year == 1582 &&
            (month < 10 || (month == 10 && day <= 4)));
    if (month < 3)
        year -= 1;

    if (isJulian)
    {
        // Julian
        return (year + year / 4 + t[month - 1] + day + 5) % 7;
    }
    else
    {
        // Gregorian (Sakamoto)
        return (year + year / 4 - year / 100 + year / 400 + t[month - 1] + day) % 7;
    }
}