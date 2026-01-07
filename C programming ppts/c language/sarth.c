#include<stdio.h>
#define SIZE 5
void main()
{
   int i,a[]={2,4,6,8,10};
   change(a,5);
}
void change(int*b,int n)
{
    int i;
    for(i=0;i<n;i++)
    *(b+1)=*(b+i)+5;
    printf("%d",*(b+1));
}


