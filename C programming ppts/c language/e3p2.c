#include <stdio.h>

int main()
{
    int hr,category,pay,rate;
    printf("Please enter the category \n 1. clerk \n 2. teacher \n 3. principle\n");
    scanf("%d",&category);
    printf("Please enter number of hours: ");
    scanf("%d", &hr);
    if (category==1)
    {
        printf("You selected the category as clerk\n");
        rate=100;
        if(hr<=44)
        {
           pay=rate*hr;
           printf("The salary to paid to the clerk is: %d", pay);
        }
        else if (hr<=50)
        {
            pay=(rate*44)+(rate*(hr-44)*2);
            printf("The salary to paid to the clerk is: %d", pay);
        }
        else
        {
            pay=(rate*44)+(rate*6*2);
            printf("The salary to paid to the clerk is: %d", pay);
        }
    }
    else if (category==2)
        {
        printf("You selected the category as teacher\n");
        rate=200;
        if(hr<=44)
        {
           pay=rate*hr;
           printf("The salary to paid to the teacher is: %d", pay);
        }
        else if (hr<=50)
        {
            pay=(rate*44)+(rate*(hr-44)*2);
            printf("The salary to paid to the teacher is: %d", pay);
        }
        else
        {
            pay=(rate*44)+(rate*6*2);
            printf("The salary to paid to the teacher is: %d", pay);
        }
    }
    else
        {
        printf("You selected the category as principle\n");
        rate=400;
        if(hr<=44)
        {
           pay=rate*hr;
           printf("The salary to paid to the principle is: %d", pay);
        }
        else if (hr<=50)
        {
            pay=(rate*44)+(rate*(hr-44)*2);
            printf("The salary to paid to the principle is: %d", pay);
        }
        else
        {
            pay=(rate*44)+(rate*6*2);
            printf("The salary to paid to the principle is: %d", pay);
        }
    }
}

