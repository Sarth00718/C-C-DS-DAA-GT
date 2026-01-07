#include<stdio.h>
#include<string.h>

int main()
{
    int i,j,count=0,n;
    char s[100];
    printf("Enter String: ");
    gets(s);
    n=strlen(s);
    for (i = 0; i < n; i++)
        {
            if (s[i] != '\0')
                {
                    count = 1;
                    for (j = i + 1; j < n; j++)
                        {
                            if (s[i] == s[j])
                            {
                                count++;
                                s[j] = '\0';
                            }
                        }
                    if (count > 1)
                        {
                            printf("'%c' is repeating %d times\n", s[i], count);
                        }
                }
        }
    return 0;
}
