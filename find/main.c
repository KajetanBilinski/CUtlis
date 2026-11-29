#include <stdio.h>
#include "dirent.h"
#include <stdbool.h>

#define RESET   "\033[0m"
#define DIRECTORY   "\033[33m"

typedef struct
{
	char path[1024];
	bool isDirectory;
} SearchResult;
SearchResult results[250];
int count = 0;

void find(char* file, char* path)
{
	DIR* dir = opendir(path);
	if (!dir)
	{
		perror(path);
		return;
	}
	struct dirent* dp;
	while ((dp = readdir(dir)) != NULL)
	{
		if (count == 250)return;
		const char* name = dp->d_name;
		if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
			continue;
		if (strstr(name, file) != NULL)
		{
			snprintf(results[count].path,
				sizeof(results[count].path),
				"%s/%s", path, name);
			results[count++].isDirectory = dp->d_type == DT_DIR;
		}

		
		if (dp->d_type == DT_DIR)
		{
			char nextPath[1024];
			snprintf(nextPath, sizeof(nextPath), "%s/%s", path, name);
			find(file, nextPath);
		}
	}
	closedir(dir);
}


int main(int argc, char* argv[])
{
	if (argc < 2 || argc > 3)
	{
		printf("USAGE:\n\tfind <file> [path] [-c count]\n\n");
		printf("MODES:\n");
		printf("\tfind <file> \t\t\tFind file/dirs in current directory\n");
		printf("\tfind <file> <path>\t\tFind files/dirs in argument path\n");
		printf("Limitation:\n Max 250 results");
		return 0;
	}
	if (argc == 3 && strcmp(argv[1], "..") == 0 || strcmp(argv[2], "..") == 0)
	{
		perror(".. is not allowed");
		return 1;
	}
	if (argc == 2)
		find(argv[1], ".");
	else
		find(argv[1], argv[2]);
	printf("Found files/directories:\n");
	for (size_t i = 0; i < count; i++)
	{
		if(results[i].isDirectory)
			printf("- "DIRECTORY"% s"RESET"\n", results[i].path);
		else
			printf("- %s\n", results[i].path);
	}
	printf("\n\n");
	return 0;
}