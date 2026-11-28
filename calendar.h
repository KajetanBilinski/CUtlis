#ifndef CALENDAR_H
#define CALENDAR_H

#include <stdbool.h>

bool isLeapYear(int year);
int getDaysInMonth(int year, int month);
int getWeekDay(int year, int month, int day);

#endif