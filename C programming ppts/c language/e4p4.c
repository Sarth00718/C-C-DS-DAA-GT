#include<stdio.h>
#include<math.h>
int main()
{
   int a,b,attempt=0;
   a=rand()%100;
   printf("the correct ans is %d",a);

   while(attempt<5)
   {
       printf("any random number between (0-100)");
       scanf("%d",&b);

       if(a==b)
       {
           printf("you won the game");
           break;
       }
       else if(a<b)
       {
           printf("your enter number is greater than the random number so you choose any smaller number");
       }
       else if(a>b)
       {
           printf("your enter number is smaller than the random number so you choose any bigger number");
       }
       attempt++;

   }
      return 0;
}
