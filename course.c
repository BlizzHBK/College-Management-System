#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <mysql/mysql.h>

#define MAX_COURSES 100
#define MAX_STUDENTS 100

struct Course
{
    int course_id;
    char course_name[50];
    int credits;
    int emp_id;
    int department_id;
};

struct Student
{
    int student_id;
    char name[50];
    int age;
    char gender[10];
    char contact[15];
    char email[50];
    int course_id;
    char address[100];
};

struct Course c[MAX_COURSES];
int c_count = 0;

struct Student s[MAX_STUDENTS];
int s_count = 0;

void clearBuffer()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

int getValidInt(char prompt[], int min, int max)
{
    int value;
    char extra;
    while (1)
    {
        printf("%s", prompt);
        if (scanf("%d%c", &value, &extra) == 2 && extra == '\n')
        {
            if (value >= min && value <= max)
            {
                return value;
            }
            printf("Error: Number must be between %d and %d!\n", min, max);
        }
        else
        {
            printf("Error: Invalid input! Please enter numbers only.\n");
            clearBuffer();
        }
    }
}

void getValidAlphaString(char prompt[], char dest[])
{
    while (1)
    {
        printf("%s", prompt);
        if (scanf(" %49[^\n]", dest) == 1)
        {
            clearBuffer();
            int valid = 1;
            int has_letter = 0;
            for (int i = 0; dest[i] != '\0'; i++)
            {
                if (isalpha(dest[i]))
                {
                    has_letter = 1;
                }
                else if (dest[i] != ' ')
                {
                    valid = 0;
                    break;
                }
            }
            if (valid == 1 && has_letter == 1)
            {
                return;
            }
            printf("Error: Numbers and special characters are not allowed! Use alphabets only.\n");
        }
        else
        {
            clearBuffer();
        }
    }
}

void printCourseInfoByID(int target_course_id)
{
    printf("----- Linked Course Details -----\n");
    printf("Course ID     : %d\n", target_course_id);
    for (int i = 0; i < c_count; i++)
    {
        if (c[i].course_id == target_course_id)
        {
            printf("Course Name   : %s\n", c[i].course_name);
            printf("Credits       : %d\n", c[i].credits);
            printf("Faculty EmpID : %d\n", c[i].emp_id);
            printf("Department ID : %d\n", c[i].department_id);
            return;
        }
    }
    printf("Course Status : Not Found (Course ID %d not registered in Course Database)\n", target_course_id);
}

void printStudentsByCourseID(int target_course_id)
{
    int found = 0;
    printf("----- Linked Student Database (Course ID: %d) -----\n", target_course_id);
    for (int i = 0; i < s_count; i++)
    {
        if (s[i].course_id == target_course_id)
        {
            printf("Student ID : %d | Name : %s | Age : %d | Contact : %s | Email : %s\n", s[i].student_id, s[i].name, s[i].age, s[i].contact, s[i].email);
            found = 1;
        }
    }
    if (found == 0)
    {
        printf("Student Status : No students enrolled in this course yet.\n");
    }
}

void addCourse()
{
    if (c_count >= MAX_COURSES)
    {
        printf("\nCourse Database Full!\n");
        return;
    }
    c[c_count].course_id = getValidInt("\nEnter Course ID (1 - 99999): ", 1, 99999);
    getValidAlphaString("Enter Course Name (Alphabets only): ", c[c_count].course_name);
    c[c_count].credits = getValidInt("Enter Credits (1 - 10): ", 1, 10);
    c[c_count].emp_id = getValidInt("Enter Faculty Employee ID (1 - 99999): ", 1, 99999);
    c[c_count].department_id = getValidInt("Enter Department ID (1 - 9999): ", 1, 9999);
    c_count++;
    printf("\nCourse Added Successfully!\n");
}

void displayCourse(int i)
{
    printf("\n========================================\n");
    printf("----- Course Details -----\n");
    printf("Course ID     : %d\n", c[i].course_id);
    printf("Course Name   : %s\n", c[i].course_name);
    printf("Credits       : %d\n", c[i].credits);
    printf("Faculty EmpID : %d\n", c[i].emp_id);
    printf("Department ID : %d\n", c[i].department_id);
    printStudentsByCourseID(c[i].course_id);
    printf("========================================\n");
}

void displayAllCourses()
{
    if (c_count == 0)
    {
        printf("\nNo Course Records Found!\n");
        return;
    }
    for (int i = 0; i < c_count; i++)
    {
        displayCourse(i);
    }
}

void searchByCourseID()
{
    int id = getValidInt("\nEnter Course ID to Search: ", 1, 99999);
    for (int i = 0; i < c_count; i++)
    {
        if (c[i].course_id == id)
        {
            displayCourse(i);
            return;
        }
    }
    printf("\nCourse Not Found!\n");
}

void searchByDepartmentID()
{
    int dept_id = getValidInt("\nEnter Department ID to Search: ", 1, 9999);
    int found = 0;
    for (int i = 0; i < c_count; i++)
    {
        if (c[i].department_id == dept_id)
        {
            displayCourse(i);
            found = 1;
        }
    }
    if (found == 0)
    {
        printf("\nNo Courses Found in This Department!\n");
    }
}

void deleteCourseByID()
{
    if (c_count == 0)
    {
        printf("\nNo Course Records to Delete!\n");
        return;
    }
    int id = getValidInt("\nEnter Course ID to Delete: ", 1, 99999);
    int found = 0;
    for (int i = 0; i < c_count; i++)
    {
        if (c[i].course_id == id)
        {
            for (int j = i; j < c_count - 1; j++)
            {
                c[j] = c[j + 1];
            }
            c_count--;
            found = 1;
            printf("\nCourse Deleted Successfully!\n");
            break;
        }
    }
    if (found == 0)
    {
        printf("\nCourse Not Found!\n");
    }
}

void updateCourseByID()
{
    if (c_count == 0)
    {
        printf("\nNo Course Records to Update!\n");
        return;
    }
    int id = getValidInt("\nEnter Course ID to Update: ", 1, 99999);
    for (int i = 0; i < c_count; i++)
    {
        if (c[i].course_id == id)
        {
            printf("\nCourse Found! Enter New Details.\n");
            c[i].course_id = getValidInt("Enter New Course ID (1 - 99999): ", 1, 99999);
            getValidAlphaString("Enter New Course Name (Alphabets only): ", c[i].course_name);
            c[i].credits = getValidInt("Enter New Credits (1 - 10): ", 1, 10);
            c[i].emp_id = getValidInt("Enter New Faculty Employee ID (1 - 99999): ", 1, 99999);
            c[i].department_id = getValidInt("Enter New Department ID (1 - 9999): ", 1, 9999);
            printf("\nCourse Updated Successfully!\n");
            return;
        }
    }
    printf("\nCourse Not Found!\n");
}

int main()
{
    int n_courses = getValidInt("How many courses do you want to add initially (0 - 100): ", 0, MAX_COURSES);
    for (int i = 0; i < n_courses; i++)
    {
        printf("\n--- Enter Course %d Details ---\n", i + 1);
        addCourse();
    }
    while (1)
    {
        printf("\n========== COURSE MANAGEMENT SYSTEM ==========\n");
        printf("1. Add Course\n");
        printf("2. Display All Courses (With Linked Student Database)\n");
        printf("3. Search By Course ID (Fetches Course + Enrolled Students)\n");
        printf("4. Search By Department ID\n");
        printf("5. Delete Course By ID\n");
        printf("6. Update Course By ID\n");
        printf("7. Exit\n");
        int choice = getValidInt("\nEnter Your Choice (1 - 7): ", 1, 7);
        switch (choice)
        {
            case 1:
                addCourse();
                break;
            case 2:
                displayAllCourses();
                break;
            case 3:
                searchByCourseID();
                break;
            case 4:
                searchByDepartmentID();
                break;
            case 5:
                deleteCourseByID();
                break;
            case 6:
                updateCourseByID();
                break;
            case 7:
                printf("\nThank You!\n");
                return 0;
        }
    }
    return 0;
}

