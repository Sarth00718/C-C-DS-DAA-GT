#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int roll;
    char name[50];
    int mark;
    char grade;
} Student;

int main() {
    int n;

    printf("Enter the number of students: ");
    scanf("%d", &n);

    Student students[n];

    for (int i = 0; i < n; i++) {
        printf("Enter the roll number of student %d: ", i + 1);
        scanf("%d", &students[i].roll);
        printf("Enter the name of student %d: ", i + 1);
        scanf("%s", students[i].name);
        printf("Enter the mark of student %d: ", i + 1);
        scanf("%d", &students[i].mark);
        
        if (students[i].mark > 90)
            students[i].grade = 'A';
        else if (students[i].mark > 80)
            students[i].grade = 'B';
        else if (students[i].mark > 70)
            students[i].grade = 'C';
        else if (students[i].mark > 60)
            students[i].grade = 'D';
        else if (students[i].mark > 50)
            students[i].grade = 'E';
        else
            students[i].grade = 'F';
    }
    printf("\n");
    printf("\n");
    printf("\nStudent Details:\n");
    printf("Roll\tName\t\tMark\tGrade\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%s\t\t%d\t%c\n", students[i].roll, students[i].name, students[i].mark, students[i].grade);
    }

    char s_name[50];
    printf("\nEnter the name of the student to search: ");
    scanf("%s", s_name);

    int flag = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(students[i].name, s_name) == 0) {
            printf("\nStudent Found:\n");
            printf("\tName\t\tMark\t\n");
            printf("\t%s\t\t%d\t\n",students[i].name, students[i].mark);
            flag = 1;
            break;
        }
    }

    if (flag!=1) {
        printf("\nStudent not found.\n");
    }
    return 0;
}