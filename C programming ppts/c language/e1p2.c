#include<stdio.h>
int main()
{
    int x;
    float y;
    char z;
    printf("enter the value of an integer for x:");
    scanf("%d",&x);
    printf("position of x is : %d \n",&x);
    printf("enter the value of an float for y:");
    scanf("%f",&y);
    printf("position of y is : %d \n",&y);
    printf("enter the value of an char for z:");
    z=getchar();
    printf("position of z is : %d \n",&z);
    return 0;
}

