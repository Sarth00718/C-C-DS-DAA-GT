#include<stdio.h>
void main()
{
    int n,val;
    printf("enter the value of n :");
    scanf("%d",&n);
    val=func(n);
    printf("value of f(%d) is %d",n,val);
}

int func(int n)
{
    if (n==0)
    return n;
    else if (n==1)
    return n;
    else
    return func(n-1)+func(n-2);
}

