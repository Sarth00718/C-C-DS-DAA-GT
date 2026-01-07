
#include<stdio.h>
int main()
{
    int x,y,z;
    printf("memory of x is:%d \n",x);
    printf("memory of y is:%d \n",y);
    z=x;
    x=y;
    y=z;
    printf("value of x after swapping is:%d\n",x);
    printf("value of y after swapping is:%d\n",y);
    return 0;
}
