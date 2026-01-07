#include <stdio.h>
#include <string.h>

#define FILES 3

int main()
{
    FILE *file;
    char target[50];
    char string[50];

    printf("Enter string to be searched: ");
    gets(target);

    file = fopen("1.txt", "r");
    while (fgets(string, sizeof(string), file) != NULL)
    {
        if (strstr(string, target) != NULL)
        {
            printf("Found\n");
            fclose(file);
            return 0;
        }
    }
    fclose(file);
    file = fopen("2.txt", "r");
    while (fgets(string, sizeof(string), file) != NULL)
    {
        if (strstr(string, target) != NULL)
        {
            printf("Found\n");
            fclose(file);
            return 0;
        }
    }
    fclose(file);
    file = fopen("3.txt", "r");
    while (fgets(string, sizeof(string), file) != NULL)
    {
        if (strstr(string, target) != NULL)
        {
            printf("Found\n");
            fclose(file);
            return 0;
        }
    }
        fclose(file);

    printf("Not found");
    return 0;
}
