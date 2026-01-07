#include<stdio.h>
#include<string.h>

void main()
{
    char str[10];
    char letter;
    int i=0,j=0;
    printf("enter string:");
    scanf("%s",&str);
    printf("enter the letter to be deleted:");
    scanf("%c",&letter);
    while(str[i] != '\0')
    {
        if(str[i]!=letter)
        {str[j]=str[i];
        j++;
        }
      i++;
    }
    str[j]='\0';
    printf("string after deleting '%c' will become '%s' ",letter,str);
}
