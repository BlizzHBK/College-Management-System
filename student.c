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

int readNumber(char message[], int min, int max) {
    char input[100];
    int value;
    char extra;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL)
            continue;

        if (sscanf(input, "%d %c", &value, &extra) == 1 &&
            value >= min && value <= max) {
            return value;
        }

        printf("Invalid Input! Enter number between %d and %d.\n",
               min, max);
    }
}

void readLine(char message[], char output[], int size) {
    printf("%s", message);

    if (fgets(output, size, stdin) != NULL) {
        output[strcspn(output, "\n")] = '\0';
    }
}

void readName(char name[]) {
    int valid, i;
    char input[100];

    while (1) {
        printf("Enter Name: ");

        if (fgets(input, sizeof(input), stdin) == NULL)
            continue;

        input[strcspn(input, "\n")] = '\0';

        valid = 1;

        if (strlen(input) == 0)
            valid = 0;

        for (i = 0; input[i] != '\0'; i++) {
            if (!((input[i] >= 'A' && input[i] <= 'Z') ||
                  (input[i] >= 'a' && input[i] <= 'z') ||
                  input[i] == ' ')) {
                valid = 0;
                break;
            }
        }

        if (valid) {
            strcpy(name, input);
            return;
        }

        printf("Invalid Name! Only alphabets and spaces allowed.\n");
    }
}

void readGender(char gender[]) {
    char input[100];

    while (1) {
        printf("Enter Gender (Male/Female): ");

        if (fgets(input, sizeof(input), stdin) == NULL)
            continue;

        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "Male") == 0 ||
            strcmp(input, "male") == 0 ||
            strcmp(input, "MALE") == 0) {
            strcpy(gender, "Male");
            return;
        }

        if (strcmp(input, "Female") == 0 ||
            strcmp(input, "female") == 0 ||
            strcmp(input, "FEMALE") == 0) {
            strcpy(gender, "Female");
            return;
        }

        printf("Invalid Gender! Enter Male or Female only.\n");
    }
}

void readContact(char contact[]) {
    int valid, i;
    char input[100];

    while (1) {
        printf("Enter Contact (10 digits): ");

        if (fgets(input, sizeof(input), stdin) == NULL)
            continue;

        input[strcspn(input, "\n")] = '\0';

        valid = 1;

        if (strlen(input) != 10)
            valid = 0;

        for (i = 0; input[i] != '\0'; i++) {
            if (input[i] < '0' || input[i] > '9') {
                valid = 0;
                break;
            }
        }

        if (valid) {
            strcpy(contact, input);
            return;
        }

        printf("Invalid Contact! Enter exactly 10 digits.\n");
    }
}

void addStudent() {
    if (s_count >= 100) {
        printf("\nStudent Database Full!\n");
        return;
    }

    printf("\nEnter Student ID: ");
    s[s_count].student_id = readNumber("", 1, 999999);

    readName(s[s_count].name);

    s[s_count].age = readNumber("Enter Age: ", 1, 120);

    readGender(s[s_count].gender);

    readContact(s[s_count].contact);

    readLine("Enter Email: ", s[s_count].email, 50);

    s[s_count].course_id =
        readNumber("Enter Course ID: ", 1, 999999);

    readLine("Enter Address: ", s[s_count].address, 100);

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

    id = readNumber("\nEnter Student ID: ", 1, 999999);

    for (int i = 0; i < s_count; i++) {
        if (s[i].student_id == id) {
            displayStudent(i);
            return;
        }
    }

    printf("\nStudent Not Found!\n");
}

void searchByCourseID() {
    int id, found = 0;

    id = readNumber("\nEnter Course ID: ", 1, 999999);

    for (int i = 0; i < s_count; i++) {
        if (s[i].course_id == id) {
            displayStudent(i);
            found = 1;
        }
    }

    if (!found) {
        printf("\nNo Students Found in This Course!\n");
    }
}

void deleteStudentByID() {
    int id, found = 0;

    if (s_count == 0) {
        printf("\nNo Student Records to Delete!\n");
        return;
    }

    id = readNumber("\nEnter Student ID to Delete: ", 1, 999999);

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

    if (!found) {
        printf("\nStudent Not Found!\n");
    }
}

void updateStudentByID() {
    int id;

    if (s_count == 0) {
        printf("\nNo Student Records to Update!\n");
        return;
    }

    id = readNumber("\nEnter Student ID to Update: ", 1, 999999);

    for (int i = 0; i < s_count; i++) {
        if (s[i].student_id == id) {

            printf("\nStudent Found! Enter New Details.\n");

            s[i].student_id =
                readNumber("Enter New Student ID: ", 1, 999999);

            readName(s[i].name);

            s[i].age =
                readNumber("Enter New Age: ", 1, 120);

            readGender(s[i].gender);

            readContact(s[i].contact);

            readLine("Enter New Email: ", s[i].email, 50);

            s[i].course_id =
                readNumber("Enter New Course ID: ", 1, 999999);

            readLine("Enter New Address: ", s[i].address, 100);

            printf("\nStudent Updated Successfully!\n");
            return;
        }
    }

    printf("\nStudent Not Found!\n");
}

int main() {
    int choice, n;

    n = readNumber(
        "How many students do you want to add (1-100): ",
        1, 100
    );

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

        choice = readNumber("\nEnter Your Choice: ", 1, 7);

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
        }
    }

    return 0;
}