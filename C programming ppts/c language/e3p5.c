#include<stdio.h>
void main()
{
int a;
printf("enter the number=");
scanf("%d",&a);

if(a%10==0)
{
    printf("you win the game in 0 turn");
}
else if(a*2%10==0)
{
    printf("you win the game in 1 turn");
}
else
{
    printf("you lose the game!!");
}
}
