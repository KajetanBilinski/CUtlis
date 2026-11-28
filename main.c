#include <stdio.h>
#include <time.h>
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
	return 1;
}

void printYear(struct tm* date) {
	printf("Year: %d\n", date->tm_year + 1900);
}

void printMonth(struct tm* date) {
	char* monthName = getMonthName(date->tm_mon);
	printf("Month: %s\n", monthName);
}

void printDay(struct tm* date) {
	printf("Day: %d\n", date->tm_mday);
}

int main(int argc, char *argv[]) 
{
	if (argc != 3) 
	{
		printf("Usage: %s <year> <month>\n", argv[0]);
		return 1;
	}
	
	char* year = argv[1];
	char* month = argv[2];
	time_t t = time(NULL);
	struct tm *dateNow = localtime(&t);
	return 0;
}

