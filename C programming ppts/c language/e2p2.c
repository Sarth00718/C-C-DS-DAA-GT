#include<stdio.h>
int main()
{
    float basic,gross,deduction,da,hra,ma,mra,pf,insurance,net;
    printf("enter the basic salary:");
    scanf("%f",&basic);
    da=0.5*basic;
    printf("value of da is: %.2f\n",da);
    mra=0.10*basic;
    printf("value of mra is: %.2f\n",mra);
    ma=0.04*basic;
    printf("value of ma is: %.2f\n",ma);
    gross=basic+da+mra+ma;
    printf("value of gross is: %.2f\n",gross);
    pf=0.05*gross;
    printf("value of pf is: %.2f\n",pf);
    insurance=0.07*gross;
    printf("value of insurance is: %.2f\n",insurance);
    deduction=insurance+pf;
    printf("value of deduction is: %.2f\n",deduction);
    net=gross-deduction;
    printf("your net salary is: %.2f\n",net);
    return 0;
}
