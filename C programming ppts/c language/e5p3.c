#include<stdio.h>
int main()
{
	int i,j;
    int m[5][4];
    double avgCP = 0;
    for(int i=0; i<5; i++)
    {
       printf("Enter marks for student %d: \n", (i+1));
       for(int j=1; j<=4; j++)
       {
           if(j == 1)
           {
            printf("Enter marks for CP: ");
            scanf("%d", &m[i][j-1]);
            printf("\n");
           }
           if(j == 2)
           {
            printf("Enter marks for CS: ");
            scanf("%d", &m[i][j-1]);
            printf("\n");
           }
           if(j == 3)
           {
            printf("Enter marks for Maths: ");
            scanf("%d", &m[i][j-1]);
            printf("\n");
           }
           if(j == 4)
           {
            printf("Enter marks for Physics: ");
            scanf("%d", &m[i][j-1]);
            printf("\n");
          }
       }
    }
    for(int i=0; i<5; i++)
    {
    int sum=0;
    for(int j=0; j<4; j++)
    sum += m[i][j];
    printf("Total marks of Student %d = %d.\n", i+1, sum);
    }
    for(int i=0; i<5; i++)
    {
    avgCP += m[i][0];
    }
    printf("Average marks scored in CP = %.2lf", (avgCP/5));
    return 0;
}
