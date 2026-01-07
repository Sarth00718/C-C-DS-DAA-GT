#include<stdio.h>
int main()
{
    int i,n,f;
    printf("enter the number to find factorial:");
    scanf("%d",&n);
    for(i=1;i<=n;i++)
    {
        f=f*i;
    }
    printf("the factorial of %d is :%d ",n,f);
    return 0;
}
