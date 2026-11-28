#include <stdio.h>
#include <time.h>
#include <stdlib.h>

char* getMonthName(int month)
{
	switch (month)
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

void printHeader(struct tm* date)
{
	printf("\n%s %d\n\nMon Tue Wed Thu Fri Sat Sun\n", getMonthName(date->tm_mon),date->tm_year+1900);
}

void printMonthDay(int weekDay, struct tm* date)
{
	weekDay += 1;
	if (weekDay == 7) weekDay = 0;
	if (weekDay != date->tm_wday)
		printf("    ");
	else 
	{
		if (date->tm_mday < 10)
			printf("0%d  ", date->tm_mday);
		else
			printf("%d  ", date->tm_mday);
		date->tm_mday++;
		mktime(date);
	}
}


void printMonth(struct tm* date)
{
	printHeader(date);
	int startMon = date->tm_mon;
	while(date->tm_mon == startMon)
	{
		for (int weekDay = 0; weekDay < 7; weekDay++)
		{
			if (date->tm_mon != startMon) return;
			printMonthDay(weekDay, date);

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
	
	int year = atoi(argv[1]) - 1900;
	int month = atoi(argv[2]) - 1;

	dateNow->tm_year = year;
	dateNow->tm_mon = month;
	dateNow->tm_mday = 1;

	mktime(dateNow);

	printMonth(dateNow);
	
	return 0;
}


