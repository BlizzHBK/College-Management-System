#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <mysql.h>

#define MAX_RECORDS 100

MYSQL *conn;

void connectDB()
{
    conn = mysql_init(NULL);
    if (mysql_real_connect(conn, "127.0.0.1", "collegeuser", "college123", "college", 3306, NULL, 0) == NULL) {
        printf("Connection failed: %s\n", mysql_error(conn));
        exit(1);
    }
}

void clearInput()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void readLine(char str[], int size)
{
    if (fgets(str, size, stdin) == NULL) {
        str[0] = '\0';
        return;
    }
    if (strchr(str, '\n') == NULL)
        clearInput();
    str[strcspn(str, "\n")] = '\0';
}

int readNumber()
{
    int n;
    if (scanf("%d", &n) != 1)
        n = -1;
    clearInput();
    return n;
}

int runQuery(const char *query)
{
    if (mysql_query(conn, query) != 0) {
        printf("MySQL error: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

void escapeSQL(char *to, const char *from, size_t size)
{
    mysql_real_escape_string(conn, to, from, strlen(from));
}

/* ---------- validated input (used by department, course, student) ---------- */

int getValidInt(const char *prompt, int min, int max)
{
    int value;
    char extra;

    while (1) {
        printf("%s", prompt);
        if (scanf("%d%c", &value, &extra) == 2 && extra == '\n') {
            if (value >= min && value <= max)
                return value;
            printf("Error: number must be between %d and %d.\n", min, max);
        } else {
            printf("Error: enter numbers only.\n");
            clearInput();
        }
    }
}

void getValidAlphaString(const char *prompt, char *dest, int size)
{
    char temp[200];
    int i, valid, hasLetter;

    while (1) {
        printf("%s", prompt);
        readLine(temp, sizeof(temp));
        valid = 1;
        hasLetter = 0;

        for (i = 0; temp[i] != '\0'; i++) {
            if (isalpha((unsigned char)temp[i]))
                hasLetter = 1;
            else if (temp[i] != ' ')
                valid = 0;
        }

        if (valid && hasLetter && (int)strlen(temp) < size) {
            strcpy(dest, temp);
            return;
        }
        printf("Error: alphabets and spaces only (maximum %d characters).\n", size - 1);
    }
}

void getValidText(const char *prompt, char *dest, int size)
{
    char temp[200];

    while (1) {
        printf("%s", prompt);
        readLine(temp, sizeof(temp));

        if (temp[0] != '\0' && (int)strlen(temp) < size) {
            strcpy(dest, temp);
            return;
        }
        printf("Error: must not be empty (maximum %d characters).\n", size - 1);
    }
}

void getValidContact(const char *prompt, char *dest)
{
    char temp[200];
    int i, valid;

    while (1) {
        printf("%s", prompt);
        readLine(temp, sizeof(temp));
        valid = (strlen(temp) == 10);

        for (i = 0; valid && temp[i] != '\0'; i++) {
            if (!isdigit((unsigned char)temp[i]))
                valid = 0;
        }

        if (valid) {
            strcpy(dest, temp);
            return;
        }
        printf("Error: contact number must be exactly 10 digits.\n");
    }
}

void getValidEmail(const char *prompt, char *dest, int size)
{
    char temp[200];
    char *at;

    while (1) {
        printf("%s", prompt);
        readLine(temp, sizeof(temp));
        at = strchr(temp, '@');

        if (at != NULL && at != temp && strchr(at, '.') != NULL &&
            strchr(temp, ' ') == NULL && (int)strlen(temp) < size) {
            strcpy(dest, temp);
            return;
        }
        printf("Error: enter a valid email (example: name@mail.com).\n");
    }
}

int sameText(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}

void getValidGender(char *dest)
{
    char temp[100];

    while (1) {
        printf("Enter Gender (Male/Female/Other): ");
        readLine(temp, sizeof(temp));

        if (sameText(temp, "male")) { strcpy(dest, "Male"); return; }
        if (sameText(temp, "female")) { strcpy(dest, "Female"); return; }
        if (sameText(temp, "other")) { strcpy(dest, "Other"); return; }

        printf("Error: enter Male, Female or Other.\n");
    }
}

/* ---------- services: the order matters ---------- */
#include "department.c"
#include "employee.c"
#include "course.c"
#include "student.c"

int main()
{
    int choice;

    connectDB();
    loadDepartments();
    loadEmployees();
    loadCourses();
    loadStudents();

    do {
        printf("\n===== ADMINISTRATION =====\n");
        printf("1. Department services\n2. Employee services\n3. Course services\n4. Student services\n0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1: departmentMenu(); break;
            case 2: employeeMenu(); break;
            case 3: courseMenu(); break;
            case 4: studentMenu(); break;
            case 0: mysql_close(conn); printf("Bye\n"); break;
            default: printf("Invalid choice\n");
        }
    } while (choice != 0);

    return 0;
}
