#include "calendar_print.h"
#include "calendar.h"

#include <stdio.h>

char* getMonthName(int month)
{
    switch (month - 1)
    {
    case 0: return "January";
    case 1: return "February";
    case 2: return "March";
    case 3: return "April";
    case 4: return "May";
    case 5: return "June";
    case 6: return "July";
    case 7: return "August";
    case 8: return "September";
    case 9: return "October";
    case 10: return "November";
    case 11: return "December";
    }
    return "";
}

char* getWeekDayName(int day)
{
    switch (day)
    {
    case 0: return "Sunday";
    case 1: return "Monday";
    case 2: return "Tuesday";
    case 3: return "Wednesday";
    case 4: return "Thursday";
    case 5: return "Friday";
    case 6: return "Saturday";
    }
    return "";
}

void printHeader(void)
{
    printf("Mon Tue Wed Thu Fri Sat Sun\n");
}

bool printMonthDay(int weekDay, int currentWeekDay, int currentMonthDay)
{
    weekDay += 1;
    if (weekDay == 7) weekDay = 0;

    if (weekDay != currentWeekDay)
    {
        printf("    ");
        return false;
    }
    else
    {
        if (currentMonthDay < 10)
            printf("0%d  ", currentMonthDay);
        else
            printf("%d  ", currentMonthDay);

        return true;
    }
}

void printGeorgeXIIIMonth(void)
{
    printHeader();
    printf("01  02  03  04  15  16  17\n18  19  20  21  22  23  24\n25  26  27  28  29  30  31");
}

void printMonth(int year, int month)
{
    printHeader();
    int currentMonthDay = 1;
    int currentWeekDay = getWeekDay(year, month, currentMonthDay);
    int lastDay = getDaysInMonth(year, month);

    while (currentMonthDay <= lastDay)
    {
        for (int weekDay = 0; weekDay < 7; weekDay++)
        {
            if (currentMonthDay > lastDay) return;

            if (printMonthDay(weekDay, currentWeekDay, currentMonthDay))
            {
                if (currentMonthDay == lastDay) return;
                currentMonthDay++;
                currentWeekDay = getWeekDay(year, month, currentMonthDay);
            }
        }
        printf("\n");
    }
}

void printYear(int year)
{
    for (int month = 1; month <= 12; month++)
    {
        if (year == 1582 && month == 10)
            printGeorgeXIIIMonth();
        else
            printMonth(year, month);
    }
}