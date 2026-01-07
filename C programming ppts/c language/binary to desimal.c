#include<stdio.h>
#include<math.h>
#include<string.h>

int binarytodesimal(char binary[])
{
    int i,desimal=0;
    int binarylength=strlen(binary);
    for(i=0;i<binarylength;i++)
    {
        if(binary[i]=='1')
     {
            desimal+=pow(2,binarylength-1-i);
        }
    }
    return desimal;
}
int main()
{
    char binary[]={1101};
    int desimalvalue=binarytodesimal(binary);
    printf("binary: %s is equal to desimal: %d \n",binary,desimalvalue);
    return 0;
}
