#include "calendar.h"
#include "calendar_print.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool validateYear(int year)
{
    if (year <= 0)
    {
        printf("Year must be greater than 0");
        return false;
    }
    return true;
}

bool validateMonth(int month)
{
    if (month < 1 || month > 12)
    {
        printf("Month must be grater than 0 and less than 13");
        return false;
    }
    return true;
}

bool validateDay(int year, int month, int day)
{
    int daysInMonth = getDaysInMonth(year, month);
    if (day < 1 || day > daysInMonth)
    {
        printf("Day must be grater than 0 and less than %d", daysInMonth);
        return false;
    }
    return true;
}

void handleMonth(int year, int month)
{
    if (year == 1582 && month == 10)
        printGeorgeXIIIMonth();
    else
        printMonth(year, month);
}

void handleYear(int year)
{
    for (int month = 1; month <= 12; month++)
    {
        printf("\n\n%s\n\n", getMonthName(month));
        handleMonth(year, month);
    }
}

void handleWeekDay(int year, int month, int day)
{
    printf("%s", getWeekDayName(getWeekDay(year, month, day)));
}

int main(int argc, char* argv[])
{
    if (argc == 2 && ((strcmp(argv[1], "help") == 0)
        || (strcmp(argv[1], "--help")) == 0) || argc < 2 || argc > 4)
    {
        printf("USAGE:\n\tcal <year> [month] [day]\n\n");
        printf("MODES:\n");
        printf("\tcal <year>\t\t\tGet year calendar\n");
        printf("\tcal <year> <month>\t\tGet month calendar\n");
        printf("\tcal <year> <month> <day>\tGet week day\n");
        return 0;
    }

    int year;
    int month;
    int day;

    if (argc == 4) // weekday
    {
        year = atoi(argv[1]);
        month = atoi(argv[2]);
        day = atoi(argv[3]);

        if (!validateYear(year) || !validateMonth(month)
            || !validateDay(year, month, day))
            return 1;

        handleWeekDay(year, month, day);
    }

    if (argc == 3) // month
    {
        year = atoi(argv[1]);
        month = atoi(argv[2]);

        if (!validateYear(year) || !validateMonth(month))
            return 1;

        printf("\n%s %d\n\n", getMonthName(month), year);
        handleMonth(year, month);
    }
    else if (argc == 2) // year
    {
        year = atoi(argv[1]);

        if (!validateYear(year))
            return 1;

        printf("\nYear %d", year);
        handleYear(year);
    }

    return 0;
}