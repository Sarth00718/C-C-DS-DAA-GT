#include<stdio.h>
#include<math.h>
#include<string.h>
struct Items
{
	char name[30];
	int quantity;
	int prize;
	int cost;
};
void function(struct Items I[])
{
	int i;
    printf("Table is given below:\n\n");
    for( i = 0; i < 5; i ++)
        printf("%s\t\t%d\t%d\t%d\n", I[i].name, I[i].quantity, I[i].prize, I[i].prize*I[i].quantity);
}
int main()
{
	int i;
    struct Items I[5];
    printf("Enter the name of item with their quantity and prize of each: \n");
    for( i = 0; i < 5; i++)
	   scanf("%s %d %d", I[i].name, &I[i].quantity, &I[i].prize);

    function(I);

	return 0;
}
