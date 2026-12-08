#include <stdio.h>
#include <string.h>

struct Student {
    int student_id;
    char name[50];
    int age;
    char gender[10];
    char contact[15];
    char email[50];
    int course_id;
    char address[100];
};

struct Student s[100];
int s_count = 0;

void clearStudentBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void addStudent() {
    if (s_count >= 100) {
        printf("\nStudent Database Full!\n");
        return;
    }

    printf("\nEnter Student ID: ");
    scanf("%d", &s[s_count].student_id);
    clearStudentBuffer();

    printf("Enter Name: ");
    scanf("%49[^\n]", s[s_count].name);
    clearStudentBuffer();

    printf("Enter Age: ");
    scanf("%d", &s[s_count].age);
    clearStudentBuffer();

    printf("Enter Gender: ");
    scanf("%9s", s[s_count].gender);
    clearStudentBuffer();

    printf("Enter Contact: ");
    scanf("%14s", s[s_count].contact);
    clearStudentBuffer();

    printf("Enter Email: ");
    scanf("%49s", s[s_count].email);
    clearStudentBuffer();

    printf("Enter Course ID: ");
    scanf("%d", &s[s_count].course_id);
    clearStudentBuffer();

    printf("Enter Address: ");
    scanf("%99[^\n]", s[s_count].address);
    clearStudentBuffer();

    s_count++;

    printf("\nStudent Added Successfully!\n");
}

void displayStudent(int i) {
    printf("\n----- Student Details -----\n");
    printf("Student ID : %d\n", s[i].student_id);
    printf("Name       : %s\n", s[i].name);
    printf("Age        : %d\n", s[i].age);
    printf("Gender     : %s\n", s[i].gender);
    printf("Contact    : %s\n", s[i].contact);
    printf("Email      : %s\n", s[i].email);
    printf("Course ID  : %d\n", s[i].course_id);
    printf("Address    : %s\n", s[i].address);
}

void displayAllStudents() {
    if (s_count == 0) {
        printf("\nNo Student Records Found!\n");
        return;
    }

    for (int i = 0; i < s_count; i++) {
        displayStudent(i);
    }
}

void searchByStudentID() {
    int id;

    printf("\nEnter Student ID: ");
    scanf("%d", &id);
    clearStudentBuffer();

    for (int i = 0; i < s_count; i++) {
        if (s[i].student_id == id) {
            displayStudent(i);
            return;
        }
    }

    printf("\nStudent Not Found!\n");
}

void searchByCourseID() {
    int id;
    int found = 0;

    printf("\nEnter Course ID: ");
    scanf("%d", &id);
    clearStudentBuffer();

    for (int i = 0; i < s_count; i++) {
        if (s[i].course_id == id) {
            displayStudent(i);
            found = 1;
        }
    }

    if (found == 0) {
        printf("\nNo Students Found in This Course!\n");
    }
}

void deleteStudentByID() {
    int id;
    int found = 0;

    if (s_count == 0) {
        printf("\nNo Student Records to Delete!\n");
        return;
    }

    printf("\nEnter Student ID to Delete: ");
    scanf("%d", &id);
    clearStudentBuffer();

    for (int i = 0; i < s_count; i++) {
        if (s[i].student_id == id) {

            for (int j = i; j < s_count - 1; j++) {
                s[j] = s[j + 1];
            }

            s_count--;
            found = 1;

            printf("\nStudent Deleted Successfully!\n");
            break;
        }
    }

    if (found == 0) {
        printf("\nStudent Not Found!\n");
    }
}

void updateStudentByID() {
    int id;

    if (s_count == 0) {
        printf("\nNo Student Records to Update!\n");
        return;
    }

    printf("\nEnter Student ID to Update: ");
    scanf("%d", &id);
    clearStudentBuffer();

    for (int i = 0; i < s_count; i++) {
        if (s[i].student_id == id) {

            printf("\nStudent Found! Enter New Details.\n");

            printf("\nEnter New Student ID: ");
            scanf("%d", &s[i].student_id);
            clearStudentBuffer();

            printf("Enter New Name: ");
            scanf("%49[^\n]", s[i].name);
            clearStudentBuffer();

            printf("Enter New Age: ");
            scanf("%d", &s[i].age);
            clearStudentBuffer();

            printf("Enter New Gender: ");
            scanf("%9s", s[i].gender);
            clearStudentBuffer();

            printf("Enter New Contact: ");
            scanf("%14s", s[i].contact);
            clearStudentBuffer();

            printf("Enter New Email: ");
            scanf("%49s", s[i].email);
            clearStudentBuffer();

            printf("Enter New Course ID: ");
            scanf("%d", &s[i].course_id);
            clearStudentBuffer();

            printf("Enter New Address: ");
            scanf("%99[^\n]", s[i].address);
            clearStudentBuffer();

            printf("\nStudent Updated Successfully!\n");
            return;
        }
    }

    printf("\nStudent Not Found!\n");
}

int main() {
    int choice, n;

    printf("How many students do you want to add (1-100): ");
    scanf("%d", &n);
    clearStudentBuffer();

    if (n < 1 || n > 100) {
        printf("Invalid student count!\n");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        printf("\nEnter Student %d Details\n", i + 1);
        addStudent();
    }

    while (1) {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search By Student ID\n");
        printf("4. Search By Course ID\n");
        printf("5. Delete Student By ID\n");
        printf("6. Update Student By ID\n");
        printf("7. Exit\n");

        printf("\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1) {
            clearStudentBuffer();
            printf("\nInvalid input!\n");
            continue;
        }

        clearStudentBuffer();

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayAllStudents();
                break;

            case 3:
                searchByStudentID();
                break;

            case 4:
                searchByCourseID();
                break;

            case 5:
                deleteStudentByID();
                break;

            case 6:
                updateStudentByID();
                break;

            case 7:
                printf("\nThank You!\n");
                return 0;

            default:
                printf("\nInvalid Choice!\n");
        }
    }

    return 0;
}