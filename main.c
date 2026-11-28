#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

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
bool isLeapYear(int year)
{
	//Julian
	if (year < 1582) 
		return (year % 4 == 0);
	//Gregorian
	return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int getDaysInMonth(int year, int month) {
	int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	if (month == 2 && isLeapYear(year))
		return 29;
	return days[month - 1];
}

//using Sakamoto algorithm and Julian calendar algorithm
int getWeekDay(int year, int month, int day) { // month: 1–12, day: 1–31
	static int t[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
	bool isJulian = (year < 1582) || (year == 1582 && month < 10);
	
	if (month < 3)
		year -= 1;

	if (isJulian) {
		// Julian
		return (year + year / 4 + t[month - 1] + day + 5) % 7;
	}
	else {
		// Gregorian (Sakamoto)
		return (year + year / 4 - year / 100 + year / 400 + t[month - 1] + day) % 7;
	}
}

void printHeader()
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

void printGeorgeXIIIMonth()
{
	
	printf("01  02  03  04  15  16  17\n18  19  20  21  22  23  24\n25  26  27  28  29  30  31");
}



void printMonth(int year, int month)
{
	printHeader();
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

bool validateDay(int year, int month,int day)
{
	int daysInMonth = getDaysInMonth(year, month);
	if (day < 1 || day > daysInMonth)
	{
		printf("Day must be grater than 0 and less than %d", daysInMonth);
		return false;
	}
	return true;
}

void handleMonth(int year,int month)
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

void handleWeekDay(int year,int month, int day)
{
	printf("%s",getWeekDayName(getWeekDay(year, month, day)));
}

int main(int argc, char* argv[]) 
{
	if (argc == 2 && ((strcmp(argv[1], "help") == 0)
		|| (strcmp(argv[1], "--help")) == 0) || argc <2 || argc>4)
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
	if (argc == 4) //weekday
	{
		year = atoi(argv[1]);
		month = atoi(argv[2]);
		day = atoi(argv[3]);
		if (!validateYear(year) || !validateMonth(month) 
			|| !validateDay(year,month,day))
			return 1;
		handleWeekDay(year,month,day);
	}
	if (argc == 3) //month
	{
		year = atoi(argv[1]);
		month = atoi(argv[2]);
		if (!validateYear(year) || !validateMonth(month))
			return 1;
		printf("\n%s %d\n\n", getMonthName(month), year);
		handleMonth(year,month);
	}
	else if (argc == 2) //year
	{
		year = atoi(argv[1]);
		if (!validateYear(year))
			return 1;
		printf("\nYear %d", year);
		handleYear(year);
	}
	return 0;
}


