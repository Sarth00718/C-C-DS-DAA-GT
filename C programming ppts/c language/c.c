#include<stdio.h>
int main()
{
  int i,j,n;
  char ch;
  printf("enter the rows");
  scanf("%d",&n);
  for(i=0;i<n;i++);
  {
    ch='A';
    for(j=0;j<i;j++);
  {
     printf("%c",j+ch);
     ch++;

  }
  printf("\n");

  }
}
