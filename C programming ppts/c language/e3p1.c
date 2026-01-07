#include <stdio.h>
#include <math.h>

int main()
{
    float a,b,c,x1,x2,d;
    printf("Enter the value of a: ");
    scanf("%f",&a);
    printf("Enter the value of b: ");
    scanf("%f",&b);
    printf("Enter the value of c: ");
    scanf("%f",&c);
    d=(b*b)-(4*a*c);

    if(d<0)
    {
        printf("There are no real roots");
    }
    else if(d==0)
    {
        x1=-b/(2*a);
        printf("Equation has same roots");
        printf("The value of X is %f",x1);
    }
    else
    {
        x1=(-b-sqrt(d))/(2*a);
        x2=(-b+sqrt(d))/(2*a);
        printf("Equation has unique roots\n");
        printf("The value of X1 is %f\n",x1);
        printf("The value of X2 is %f",x2);
    }

    return 0;
}
