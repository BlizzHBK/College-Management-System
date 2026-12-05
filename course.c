#include <stdio.h>
#include <string.h>
#include <mysql/mysql.h>

struct Course {
    int course_id;
    char course_name[50];
    int credits;
    int emp_id;
};

struct Course c[50];
int c_count = 0;

void clearCourseBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void loadCourseData() {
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
}

void addCourse() {
    if (c_count == 50) {
        printf("\nCourse Database Full!\n");
        return;
    }

    printf("\nEnter Course ID (e.g., 511): ");
    scanf("%d", &c[c_count].course_id);
    clearCourseBuffer();

    printf("Enter Course Name: ");
    scanf("%49[^\n]", c[c_count].course_name);
    clearCourseBuffer();

    printf("Enter Credits: ");
    scanf("%d", &c[c_count].credits);
    clearCourseBuffer();

    printf("Enter Assigned Faculty Emp ID: ");
    scanf("%d", &c[c_count].emp_id);
    clearCourseBuffer();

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

void searchCourseByID() {
    int id;
    int found = 0;

    printf("\nEnter Course ID to Search: ");
    scanf("%d", &id);
    clearCourseBuffer();

    for (int i = 0; i < c_count; i++) {
        if (c[i].course_id == id) {
            printf("\n----- Course Details -----\n");
            printf("Course ID   : %d\n", c[i].course_id);
            printf("Course Name : %s\n", c[i].course_name);
            printf("Credits     : %d\n", c[i].credits);
            printf("Faculty ID  : %d\n", c[i].emp_id);
            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("\nCourse ID %d Not Found!\n", id);
    }
}

void updateCourse() {
    int id;
    printf("\nEnter Course ID to Update: ");
    scanf("%d", &id);
    clearCourseBuffer();

    for (int i = 0; i < c_count; i++) {
        if (c[i].course_id == id) {
            printf("Enter New Course Name: ");
            scanf("%49[^\n]", c[i].course_name);
            clearCourseBuffer();

            printf("Enter New Credits: ");
            scanf("%d", &c[i].credits);
            clearCourseBuffer();

            printf("Enter New Faculty Emp ID: ");
            scanf("%d", &c[i].emp_id);
            clearCourseBuffer();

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
    clearCourseBuffer();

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

int main() {
    loadCourseData();
    int choice;

    while (1) {
        printf("\n===== COURSE MANAGEMENT SYSTEM =====\n");
        printf("1. Display All Courses\n");
        printf("2. Add New Course\n");
        printf("3. Search Course by ID\n");
        printf("4. Update Course by ID\n");
        printf("5. Delete Course by ID\n");
        printf("6. Exit\n");

        printf("\nEnter Your Choice: ");
        if (scanf("%d", &choice) != 1) {
            clearCourseBuffer();
            printf("\nInvalid input! Enter a number.\n");
            continue;
        }
        clearCourseBuffer();

        if (choice == 6) {
            printf("\nExiting Course Module...\n");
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
                searchCourseByID();
                break;
            case 4:
                updateCourse();
                break;
            case 5:
                deleteCourse();
                break;
            default:
                printf("\nInvalid Choice!\n");
        }
    }

    return 0;
}
