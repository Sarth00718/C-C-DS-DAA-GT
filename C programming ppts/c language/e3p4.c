#include <stdio.h>
int main()
{
    float ct,tutorial,se,lpw,see,total,a,b,c,d,e;
    printf("Enter the marks of class test: ");
    scanf("%f",&ct);
    printf("Enter the marks of tutorial: ");
    scanf("%f",&tutorial);
    printf("Enter the marks of SE: ");
    scanf("%f",&se);
    printf("Enter the marks of LPW: ");
    scanf("%f",&lpw);
    printf("Enter the marks of SEE: ");
    scanf("%f",&see);
    a=0.12*ct;
    b=0.12*tutorial;
    c=0.16*se;
    d=0.2*lpw;
    e=0.4*see;
    total=(a+b+c+d+e);
    if (100<=total>91)
    {
        printf ("You have A+ grade");
    }
    else if (89.99<total>81)
    {
        printf ("You have A grade");
    }
    else if (79.99<total>71)
    {
        printf ("You have B+ grade");
    }
    else if (69.99<total>61)
    {
        printf ("You have B grade");
    }
    else if (59.99<total>51)
    {
        printf ("You have C+ grade");
    }
    else if (40<=total)
    {
        printf ("You have C grade");
    }
     else
    {
        printf ("You have F grade");
    }
    return 0;
}
