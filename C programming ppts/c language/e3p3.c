#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int a,b;
    srand(time(0));
    a=rand()%10;
    printf("Please enter your guess between 0 to 9: ");
    scanf("%d",&b);
    if (a==b)
    {
        printf("You won the game");
    }
    else
    {
        printf("You lose the game\n");
        printf("Correct answer is:%d",a);
    }
    return 0;
}
