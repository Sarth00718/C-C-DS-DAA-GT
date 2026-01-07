#include<stdio.h>
int main()
{
    int x,y;
    printf("enter the value of x:");
    scanf("%d",&x);
    printf("enter the value of y:");
    scanf("%d",&y);
    (x<y)?printf("the value of y is greater that is:%d \n",y):printf("the value of x is greater that is:%d \n",x);
    return 0;
}
