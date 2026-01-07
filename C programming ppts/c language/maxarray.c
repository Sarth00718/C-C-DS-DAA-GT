#include<stdio.h>
int main()
{
    int a[5],i,m=0;
    for(i=0;i<5;i++)
    {
        printf("enter the %d element :",i+1);
        scanf("%d",&a[i]);
    }
    printf("the array is:");
    for(i=0;i<5;i++)
    {
        printf("%d\t",a[i]);
    }
     for(i=0;i<5;i++)
    {
        m=m>a[i]?m:a[i];
    }
    printf("\n the element is %d and its position is %d",a[i],i);
    return 0;
}
