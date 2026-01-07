#include<stdio.h>
void currency(int n);

int main()
{
    int n;
    printf("enter currency:");
    scanf("%d",&n);
    currency(n);
}

void currency(int n)
{

int note[8]={500,200,100,10,20,5,1,2};
int count=0,i;
for(i=0;i<=n;i++)
{
    if(note[i]<=n)
    {
        count=n/note[i];
        n=n%note[i];
    }
    printf("number of notes required of %d is %d\n",note[i],count);
}
}
