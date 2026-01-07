#include<stdio.h>
int main()
{
    int num,i,prime,c=0;
    printf("enter the num");
    scanf("%d",&num);
    for(i=1;i<=num;i++)
    {
        if(num%i==0)
        c++;
    }
    if(c==2)
        printf("this is prime num");
    else
        printf("this is not prime num");
    return 0;
}
