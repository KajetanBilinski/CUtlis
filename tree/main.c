#include <stdio.h>
#include "dirent.h"

#define RESET   "\033[0m"
#define DIRECTORY   "\033[33m"

void walk(char* path, int level)
{
	char levelChar[256] = "";
	for (int i = 0; i < level; i++)
		strcat_s(levelChar, sizeof(levelChar), "    ");

	DIR* dir = opendir(path);
	if (!dir)
	{
		perror("Directory doesn't exists");
		return 1;
	}
	struct dirent* dp;
	while ((dp = readdir(dir)) != NULL)
	{
		const char* name = dp->d_name;
		if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
			continue;
		
		if (dp->d_type == DT_DIR)
		{
			printf(DIRECTORY "%s%s" RESET "\n", levelChar, name);

			char nextPath[1024];
			snprintf(nextPath, sizeof(nextPath), "%s/%s", path, name);

			walk(nextPath, level + 1);
		}
		else
		{
			printf("%s%s\n", levelChar, name);
		}

	}
	closedir(dir);
}


int main(int argc, char* argv[])
{
	if (argc > 2)
	{
		printf("USAGE:\n\ttree [path]\n\n");
		return 0;
	}
	if (argc == 2 &&strcmp(argv[1], "..") == 0)
	{
		perror(".. is not allowed");
		return 1;
	}
	if(argc == 1)
		walk(".", 0);
	else
		walk(argv[1], 0);
	return 0;
}