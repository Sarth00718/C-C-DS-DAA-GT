#include<stdio.h>
int main()
{
    int n, i, max, p;
    printf("Enter size of array:");
    scanf("%d", &n);
    int a[n];
    for(i=0;i<=n-1;i++)
    {
        scanf("%d", &a[i]);
    }
    max=a[0];
    for(i=1;i<=n-1;i++)
    {
        if(max<a[i])
        {
            max=a[i];
            p=i;
        }
    }
    printf("maximum is %d and position is %d", max, p+1);
}
