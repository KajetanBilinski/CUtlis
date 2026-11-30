#include <stdio.h>
#include <windows.h>

#define _CRT_SECURE_NO_WARNINGS

void openFile(char* path)
{
	FILE* file = fopen(path, "r");
	if (file == NULL)
	{
		perror(path);
		return;
	}
	int c;
	while ((c = fgetc(file)) != EOF)
		putchar(c);
	fclose(file);
}

int main(int argc, char* argv[])
{
	#ifdef _WIN32
		SetConsoleOutputCP(CP_UTF8);
	#endif
	if (argc != 2)
	{
		printf("USAGE:\n\cat <filepath>\n\n");
		return 0;
	}
	openFile(argv[1]);
}