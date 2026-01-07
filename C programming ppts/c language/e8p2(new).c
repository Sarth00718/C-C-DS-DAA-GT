#include<stdio.h>
#include<math.h>
#include<string.h>
struct complex
{
	float real;
	float imaginary;
} c1, c2;

void functionadd(struct complex c1, struct complex c2)
{
    printf("\nAddition of two complex number = %f + i(%f)", c1.real + c2.real, c1.imaginary + c2.imaginary);
}
int main()
{
    printf("Enter first complex number: ");
    scanf("%f %f", &c1.real, &c1.imaginary);
    printf("Enter second other complex number:");
    scanf("%f %f", &c2.real, &c2.imaginary);
    functionadd(c1, c2);
    return 0;
}
