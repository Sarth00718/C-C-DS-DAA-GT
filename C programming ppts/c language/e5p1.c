#include<stdio.h>
int main()
{
    int n,i,j,temp;
    printf("Enter size of array");
    scanf("%d",&n);
    int a[n];
    for(i=0;i<n;i++)
    {
        printf("Enter values for array");
        scanf("%d",&a[i]);
    }
    for(i=0,j=n-1;i<=(n-1)/2;i++,j--)
    {
        temp=a[i];
        a[i]=a[j];
        a[j]=temp;
    }
    for(j=0;j<n;j++)
    {
        printf("%d",a[j]);
        printf("\n");
    }
}
