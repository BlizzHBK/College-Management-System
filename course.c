#include <stdio.h>
#include <string.h>
#include <mysql/mysql.h>

#define MAX_COURSES 100

struct Course {
    int course_id;
    char course_name[50];
    int credits;
    int emp_id;
    int department_id;
};

struct Course c[MAX_COURSES];
int c_count = 0;

void clearCourseBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void addCourse() {
    if (c_count >= MAX_COURSES) {
        printf("\nCourse Database Full!\n");
        return;
    }

    printf("\nEnter Course ID: ");
    scanf("%d", &c[c_count].course_id);
    clearCourseBuffer();

    printf("Enter Course Name: ");
    scanf("%49[^\n]", c[c_count].course_name);
    clearCourseBuffer();

    printf("Enter Credits: ");
    scanf("%d", &c[c_count].credits);
    clearCourseBuffer();

    printf("Enter Faculty Employee ID: ");
    scanf("%d", &c[c_count].emp_id);
    clearCourseBuffer();

    printf("Enter Department ID: ");
    scanf("%d", &c[c_count].department_id);
    clearCourseBuffer();

    c_count++;

    printf("\nCourse Added Successfully!\n");
}

void displayCourse(int i) {
    printf("\n----- Course Details -----\n");
    printf("Course ID     : %d\n", c[i].course_id);
    printf("Course Name   : %s\n", c[i].course_name);
    printf("Credits       : %d\n", c[i].credits);
    printf("Faculty EmpID : %d\n", c[i].emp_id);
    printf("Department ID : %d\n", c[i].department_id);
}

void displayAllCourses() {
    if (c_count == 0) {
        printf("\nNo Course Records Found!\n");
        return;
    }

    for (int i = 0; i < c_count; i++) {
        displayCourse(i);
    }
}

void searchByCourseID() {
    int id;

    printf("\nEnter Course ID to Search: ");
    scanf("%d", &id);
    clearCourseBuffer();

    for (int i = 0; i < c_count; i++) {
        if (c[i].course_id == id) {
            displayCourse(i);
            return;
        }
    }

    printf("\nCourse Not Found!\n");
}

void searchByDepartmentID() {
    int dept_id;
    int found = 0;

    printf("\nEnter Department ID to Search: ");
    scanf("%d", &dept_id);
    clearCourseBuffer();

    for (int i = 0; i < c_count; i++) {
        if (c[i].department_id == dept_id) {
            displayCourse(i);
            found = 1;
        }
    }

    if (found == 0) {
        printf("\nNo Courses Found in This Department!\n");
    }
}

void deleteCourseByID() {
    int id;
    int found = 0;

    if (c_count == 0) {
        printf("\nNo Course Records to Delete!\n");
        return;
    }

    printf("\nEnter Course ID to Delete: ");
    scanf("%d", &id);
    clearCourseBuffer();

    for (int i = 0; i < c_count; i++) {
        if (c[i].course_id == id) {
            for (int j = i; j < c_count - 1; j++) {
                c[j] = c[j + 1];
            }

            c_count--;
            found = 1;

            printf("\nCourse Deleted Successfully!\n");
            break;
        }
    }

    if (found == 0) {
        printf("\nCourse Not Found!\n");
    }
}

void updateCourseByID() {
    int id;

    if (c_count == 0) {
        printf("\nNo Course Records to Update!\n");
        return;
    }

    printf("\nEnter Course ID to Update: ");
    scanf("%d", &id);
    clearCourseBuffer();

    for (int i = 0; i < c_count; i++) {
        if (c[i].course_id == id) {
            printf("\nCourse Found! Enter New Details.\n");

            printf("\nEnter New Course ID: ");
            scanf("%d", &c[i].course_id);
            clearCourseBuffer();

            printf("Enter New Course Name: ");
            scanf("%49[^\n]", c[i].course_name);
            clearCourseBuffer();

            printf("Enter New Credits: ");
            scanf("%d", &c[i].credits);
            clearCourseBuffer();

            printf("Enter New Faculty Employee ID: ");
            scanf("%d", &c[i].emp_id);
            clearCourseBuffer();

            printf("Enter New Department ID: ");
            scanf("%d", &c[i].department_id);
            clearCourseBuffer();

            printf("\nCourse Updated Successfully!\n");
            return;
        }
    }

    printf("\nCourse Not Found!\n");
}

// =========================================================================
// CONNECTOR FUNCTION (Used when linking with your friend's Student array)
// =========================================================================
void printCourseInfoByID(int target_course_id) {
    for (int i = 0; i < c_count; i++) {
        if (c[i].course_id == target_course_id) {
            printf("Course Name   : %s\n", c[i].course_name);
            printf("Credits       : %d\n", c[i].credits);
            printf("Faculty EmpID : %d\n", c[i].emp_id);
            printf("Department ID : %d\n", c[i].department_id);
            return;
        }
    }
    printf("Course Name   : Not Found (ID %d not registered)\n", target_course_id);
}

int main() {
    int choice, n;

    printf("How many courses do you want to add (1-%d): ", MAX_COURSES);
    scanf("%d", &n);
    clearCourseBuffer();

    if (n < 1 || n > MAX_COURSES) {
        printf("Invalid course count!\n");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        printf("\nEnter Course %d Details\n", i + 1);
        addCourse();
    }

    while (1) {
        printf("\n===== COURSE MANAGEMENT SYSTEM =====\n");
        printf("1. Add Course\n");
        printf("2. Display All Courses\n");
        printf("3. Search By Course ID\n");
        printf("4. Search By Department ID\n");
        printf("5. Delete Course By ID\n");
        printf("6. Update Course By ID\n");
        printf("7. Exit\n");

        printf("\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1) {
            clearCourseBuffer();
            printf("\nInvalid input!\n");
            continue;
        }

        clearCourseBuffer();

        switch (choice) {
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

            default:
                printf("\nInvalid Choice!\n");
        }
    }

    return 0;
}
