#include <stdio.h>
#include <string.h>
#include <mysql/mysql.h>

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

struct Course {
    int course_id;
    char course_name[50];
    int credits;
    int emp_id;
};

struct Student s[100];
int s_count = 0;

struct Course c[50];
int c_count = 0;

void clearBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void loadSampleData() {
    int c_ids[10] = {501, 502, 503, 504, 505, 506, 507, 508, 509, 510};
    char c_names[10][50] = {
        "Data_Structures",
        "Operating_Systems",
        "AIML_Fundamentals",
        "Database_Systems",
        "Computer_Networks",
        "Machine_Learning",
        "Deep_Learning",
        "Python_Programming",
        "Cloud_Computing",
        "Compiler_Design"
    };
    int creds[10] = {4, 4, 4, 3, 3, 4, 4, 3, 3, 4};
    int e_ids[10] = {1001, 1002, 1003, 1004, 1005, 1001, 1002, 1003, 1004, 1005};

    for (int i = 0; i < 10; i++) {
        c[i].course_id = c_ids[i];
        strcpy(c[i].course_name, c_names[i]);
        c[i].credits = creds[i];
        c[i].emp_id = e_ids[i];
        c_count++;
    }

    int s_ids[10] = {101, 102, 103, 104, 105, 106, 107, 108, 109, 110};
    char s_names[10][50] = {
        "Rahul", "Harsh", "Shivratna", "Sneha", "Aarav",
        "Priya", "Rohan", "Ananya", "Vikram", "Neha"
    };
    int ages[10] = {20, 19, 20, 19, 21, 20, 20, 19, 21, 20};
    char genders[10][10] = {
        "Male", "Male", "Male", "Female", "Male",
        "Female", "Male", "Female", "Male", "Female"
    };
    char contacts[10][15] = {
        "9876543210", "9876543211", "9876543212", "9876543213", "9876543214",
        "9876543215", "9876543216", "9876543217", "9876543218", "9876543219"
    };
    char emails[10][50] = {
        "rahul@gmail.com", "harsh@gmail.com", "shiv@gmail.com", "sneha@gmail.com", "aarav@gmail.com",
        "priya@gmail.com", "rohan@gmail.com", "ananya@gmail.com", "vikram@gmail.com", "neha@gmail.com"
    };
    char addresses[10][100] = {
        "Mumbai", "Thane", "Pune", "Navi_Mumbai", "Mumbai",
        "Thane", "Kalyan", "Panvel", "Mumbai", "Thane"
    };

    for (int i = 0; i < 10; i++) {
        s[i].student_id = s_ids[i];
        strcpy(s[i].name, s_names[i]);
        s[i].age = ages[i];
        strcpy(s[i].gender, genders[i]);
        strcpy(s[i].contact, contacts[i]);
        strcpy(s[i].email, emails[i]);
        s[i].course_id = c_ids[i];
        strcpy(s[i].address, addresses[i]);
        s_count++;
    }
}

void addCourse() {
    printf("\nEnter Course ID (e.g., 511): ");
    scanf("%d", &c[c_count].course_id);
    clearBuffer();

    printf("Enter Course Name: ");
    scanf("%49[^\n]", c[c_count].course_name);
    clearBuffer();

    printf("Enter Credits: ");
    scanf("%d", &c[c_count].credits);
    clearBuffer();

    printf("Enter Assigned Faculty Emp ID: ");
    scanf("%d", &c[c_count].emp_id);
    clearBuffer();

    c_count++;
    printf("\nCourse Added Successfully!\n");
}

void displayAllCourses() {
    if (c_count == 0) {
        printf("\nNo Courses Found!\n");
        return;
    }

    printf("\n----- ALL COURSES (IDs 501 - 510) -----\n");
    for (int i = 0; i < c_count; i++) {
        printf("Course ID: %d | Name: %-20s | Credits: %d | Emp ID: %d\n",
               c[i].course_id, c[i].course_name, c[i].credits, c[i].emp_id);
    }
}

void updateCourse() {
    int id;
    printf("\nEnter Course ID to Update: ");
    scanf("%d", &id);
    clearBuffer();

    for (int i = 0; i < c_count; i++) {
        if (c[i].course_id == id) {
            printf("Enter New Course Name: ");
            scanf("%49[^\n]", c[i].course_name);
            clearBuffer();

            printf("Enter New Credits: ");
            scanf("%d", &c[i].credits);
            clearBuffer();

            printf("Enter New Faculty Emp ID: ");
            scanf("%d", &c[i].emp_id);
            clearBuffer();

            printf("\nCourse Updated Successfully!\n");
            return;
        }
    }
    printf("\nCourse ID Not Found!\n");
}

void deleteCourse() {
    int id;
    printf("\nEnter Course ID to Delete: ");
    scanf("%d", &id);
    clearBuffer();

    for (int i = 0; i < c_count; i++) {
        if (c[i].course_id == id) {
            for (int j = i; j < c_count - 1; j++) {
                c[j] = c[j + 1];
            }
            c_count--;
            printf("\nCourse Deleted Successfully!\n");
            return;
        }
    }
    printf("\nCourse ID Not Found!\n");
}

void addStudent() {
    printf("\nEnter Student ID: ");
    scanf("%d", &s[s_count].student_id);
    clearBuffer();

    printf("Enter Name: ");
    scanf("%49[^\n]", s[s_count].name);
    clearBuffer();

    printf("Enter Age: ");
    scanf("%d", &s[s_count].age);
    clearBuffer();

    printf("Enter Gender: ");
    scanf("%9s", s[s_count].gender);
    clearBuffer();

    printf("Enter Contact: ");
    scanf("%14s", s[s_count].contact);
    clearBuffer();

    printf("Enter Email: ");
    scanf("%49s", s[s_count].email);
    clearBuffer();

    printf("Enter Course ID (501 - 510): ");
    scanf("%d", &s[s_count].course_id);
    clearBuffer();

    printf("Enter Address: ");
    scanf("%99[^\n]", s[s_count].address);
    clearBuffer();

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

void searchCourseAndStudents() {
    int cid;
    int course_found = 0;
    int student_found = 0;

    printf("\nEnter Course ID to Search (501 - 510): ");
    if (scanf("%d", &cid) != 1) {
        clearBuffer();
        printf("\nInvalid input! Please enter a number.\n");
        return;
    }
    clearBuffer();

    for (int i = 0; i < c_count; i++) {
        if (c[i].course_id == cid) {
            printf("\n========================================\n");
            printf("  COURSE DETAILS (ID: %d)\n", c[i].course_id);
            printf("========================================\n");
            printf("Course Name : %s\n", c[i].course_name);
            printf("Credits     : %d\n", c[i].credits);
            printf("Faculty ID  : %d\n", c[i].emp_id);
            course_found = 1;
            break;
        }
    }

    if (course_found == 0) {
        printf("\nCourse ID %d Not Found!\n", cid);
        return;
    }

    printf("\n--- ENROLLED STUDENTS IN COURSE %d ---\n", cid);
    for (int i = 0; i < s_count; i++) {
        if (s[i].course_id == cid) {
            displayStudent(i);
            student_found = 1;
        }
    }

    if (student_found == 0) {
        printf("No Students Enrolled in this Course yet.\n");
    }
}

void displayAllMerged() {
    printf("\n========================================================================\n");
    printf("  MERGED STUDENT & COURSE REPORT\n");
    printf("========================================================================\n");

    if (s_count == 0) {
        printf("No records available.\n");
        return;
    }

    for (int i = 0; i < s_count; i++) {
        char cname[50] = "Not_Assigned";

        for (int j = 0; j < c_count; j++) {
            if (c[j].course_id == s[i].course_id) {
                strcpy(cname, c[j].course_name);
                break;
            }
        }

        printf("Student ID: %d (%-10s) | Course ID: %d (%-18s) | City: %s\n",
               s[i].student_id, s[i].name, s[i].course_id, cname, s[i].address);
    }
}

int main() {
    loadSampleData();
    int choice;

    while (1) {
        printf("\n===== COLLEGE MANAGEMENT (COURSE + STUDENT) =====\n");
        printf("1. Display All Courses (501 - 510)\n");
        printf("2. Add New Course\n");
        printf("3. Update Course by ID\n");
        printf("4. Delete Course by ID\n");
        printf("5. Add New Student (8 Fields)\n");
        printf("6. Connector: Search Course ID (Shows Course + Students)\n");
        printf("7. Display All Merged Student-Course Records\n");
        printf("8. Exit\n");

        printf("\nEnter Your Choice: ");
        if (scanf("%d", &choice) != 1) {
            clearBuffer();
            printf("\nInvalid input! Enter a number between 1 and 8.\n");
            continue;
        }
        clearBuffer();

        if (choice == 8) {
            printf("\nThank You! Exiting...\n");
            break;
        }

        switch (choice) {
            case 1:
                displayAllCourses();
                break;
            case 2:
                addCourse();
                break;
            case 3:
                updateCourse();
                break;
            case 4:
                deleteCourse();
                break;
            case 5:
                addStudent();
                break;
            case 6:
                searchCourseAndStudents();
                break;
            case 7:
                displayAllMerged();
                break;
            default:
                printf("\nInvalid Choice! Enter 1 - 8.\n");
        }
    }

    return 0;
}
