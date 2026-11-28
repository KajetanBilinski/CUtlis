#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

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
bool isLeapYear(int year)
{
	return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int getDaysInMonth(int year, int month) {
	int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	if (month == 2 && isLeapYear(year))
		return 29;
	return days[month - 1];
}

//using Sakamoto algorithm
int getWeekDay(int year, int month, int day) { // month: 1–12, day: 1–31
	static int t[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
	if (month < 3)
		year -= 1;
	return (year + year / 4 - year / 100 + year / 400 + t[month - 1] + day) % 7;
}

void printHeader(int year, int month)
{
	printf("\n%s %d\n\nMon Tue Wed Thu Fri Sat Sun\n", 
		getMonthName(month),
		year);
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


void printMonth(int year, int month)
{
	printHeader(year,month);
	int currentMonthDay = 1;
	int currentWeekDay = getWeekDay(year,month, currentMonthDay);
	int lastDay = getDaysInMonth(year, month);
	while(currentMonthDay <= lastDay)
	{
		for (int weekDay = 0; weekDay < 7; weekDay++)
		{
			if (currentMonthDay > lastDay) return;
			if (printMonthDay(weekDay, currentWeekDay, currentMonthDay))
			{
				currentMonthDay++;
				currentWeekDay = getWeekDay(year, month, currentMonthDay);
			}
		}
		printf("\n");
	}
}

int main(int argc, char *argv[]) 
{
	if (argc != 3) 
	{
		printf("Usage: %s <year> <month>\n", argv[0]);
		return 1;
	}
	time_t t = time(NULL);
	struct tm* dateNow = localtime(&t);
	
	int year = atoi(argv[1]);
	int month = atoi(argv[2]);

	printMonth(year,month);
	
	return 0;
}


