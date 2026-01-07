#include<stdio.h>
void main()
{
  int i,j,k;
  char ch;
  printf("enter the number of rows=");
  scanf("%d",&k);

  for(i=0;i<k;i++)
  {
      ch='A';
     for(j=0;j<=i;j++)
     {
         printf("%c",ch);
         ch++;
     }

     printf("\n");
  }
}
