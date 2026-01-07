#include <stdio.h>
struct employee
{
    char name[10];
    int id;
    float Basic_salary;
};

 void main()
{
    float T1,T2,T3,DA1,HRA1,DA2,HRA2,DA3,HRA3,Basic_salary;
    struct employee e,e1,e2;
   
    printf("Input Values \n");
    printf("Enter the values(ID,Salary):");
    scanf("%d %f",&e.id,&e.Basic_salary);
    printf("Enter the name:");
    scanf("%s",e.name);
   
    printf("\nEnter the values(ID,Salary):");
    scanf("%d %f",&e1.id,&e1.Basic_salary);
    printf("Enter the name:");
    scanf("%s",e1.name);
   
    printf("\nEnter the values(ID,Salary):");
    scanf("%d %f",&e2.id,&e2.Basic_salary);
    printf("Enter the name:");
    scanf("%s",e2.name);
   
    DA1=0.5*(e.Basic_salary);
    HRA1=0.1*(e.Basic_salary);
    DA2=0.5*(e1.Basic_salary);
    HRA2=0.1*(e1.Basic_salary);
    DA3=0.5*(e2.Basic_salary);
    HRA3=0.1*(e2.Basic_salary);
    
    printf("%s %d %f %f %f\n",e.name,e.id,e.Basic_salary,DA1,HRA1);
    printf("%s %d %f %f %f\n",e1.name,e1.id,e1.Basic_salary,DA2,HRA2);
    printf("%s %d %f %f %f\n",e2.name,e2.id,e2.Basic_salary,DA3,HRA3);
    
    T1=e.Basic_salary+DA1+HRA1;
    T2=e1.Basic_salary+DA2+HRA2;
    T3=e2.Basic_salary+DA3+HRA3;
    
    printf("\nThe Total Salary is : \n");
    printf("The Total is of %s is %f.\n",e.name,T1);
    printf("The Total is of %s is %f.\n",e1.name,T2);
    printf("The Total is of %s is %f.\n",e2.name,T3);
    
    printf("THE MAXIMUM SALARY \n");
    if(T1>T2 && T1>T3)
    {
        printf("The %s has maxium salary %f.\n",e.name,T1);
    }
    else if(T2>T3 && T2>T1)
    {
        printf("The %s has maxium salary %f.\n",e1.name,T2);
    }
    else
    {
        printf("The %s has maxium salary %f.\n",e2.name,T3);
    }
}


