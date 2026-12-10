struct Course {
    int id;
    char name[51];
    char code[11];
    int credits;
    int teacher_id;
    int dept_id;
};

struct Course courses[MAX_RECORDS];
int courseCount = 0;

int findCourseIndex(int id)
{
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].id == id)
            return i;
    }
    return -1;
}

void loadCourses(void)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    courseCount = 0;

    if (!runQuery("SELECT id, name, code, credits, teacher_id, dept_id FROM course ORDER BY id"))
        return;

    result = mysql_store_result(conn);
    if (result == NULL) {
        printf("Could not read courses: %s\n", mysql_error(conn));
        return;
    }

    while ((row = mysql_fetch_row(result)) != NULL && courseCount < MAX_RECORDS) {
        struct Course *c = &courses[courseCount];

        c->id = atoi(row[0] ? row[0] : "0");
        snprintf(c->name, sizeof(c->name), "%s", row[1] ? row[1] : "");
        snprintf(c->code, sizeof(c->code), "%s", row[2] ? row[2] : "");
        c->credits = row[3] ? atoi(row[3]) : 0;
        c->teacher_id = row[4] ? atoi(row[4]) : 0;
        c->dept_id = row[5] ? atoi(row[5]) : 0;
        courseCount++;
    }

    mysql_free_result(result);
}

/* Used by the student service to show the course linked to a student. */
void printCourseInfoByID(int courseId)
{
    int index = findCourseIndex(courseId);
    int t;

    printf("----- Linked Course Details -----\n");

    if (index == -1) {
        printf("Course ID %d is not registered in the course table.\n", courseId);
        return;
    }

    t = findEmployeeIndex(courses[index].teacher_id);

    printf("Course ID : %d\n", courses[index].id);
    printf("Course    : %s (%s)\n", courses[index].name, courses[index].code);
    printf("Credits   : %d\n", courses[index].credits);
    printf("Teacher   : %s\n", t == -1 ? "Unknown" : employees[t].name);
    printf("Dept ID   : %d\n", courses[index].dept_id);
}

void addCourse(void)
{
    struct Course c;
    char nameEsc[2 * sizeof(c.name) + 1];
    char codeEsc[2 * sizeof(c.code) + 1];
    char query[400];

    if (courseCount >= MAX_RECORDS) {
        printf("Course list is full (maximum %d in the display cache).\n", MAX_RECORDS);
        return;
    }

    c.id = getValidInt("Enter Course ID (1 - 99999): ", 1, 99999);

    if (findCourseIndex(c.id) != -1) {
        printf("Course ID already exists.\n");
        return;
    }

    getValidAlphaString("Enter Course Name: ", c.name, sizeof(c.name));
    getValidText("Enter Course Code (example CS101): ", c.code, sizeof(c.code));
    c.credits = getValidInt("Enter Credits (1 - 10): ", 1, 10);
    c.teacher_id = getValidInt("Enter Teacher (Employee) ID: ", 1, 99999);

    if (findEmployeeIndex(c.teacher_id) == -1) {
        printf("Teacher with ID %d not found.\n", c.teacher_id);
        return;
    }

    c.dept_id = getValidInt("Enter Department ID: ", 1, 9999);

    if (findDepartmentIndex(c.dept_id) == -1) {
        printf("Department with ID %d not found.\n", c.dept_id);
        return;
    }

    escapeSQL(nameEsc, c.name, sizeof(nameEsc));
    escapeSQL(codeEsc, c.code, sizeof(codeEsc));

    snprintf(query, sizeof(query),
        "INSERT INTO course (id,name,code,credits,teacher_id,dept_id) "
        "VALUES (%d,'%s','%s',%d,%d,%d)",
        c.id, nameEsc, codeEsc, c.credits, c.teacher_id, c.dept_id);

    if (runQuery(query)) {
        loadCourses();
        printf("Course added successfully.\n");
    }
}

void viewCourses(void)
{
    int t;

    if (courseCount == 0) {
        printf("No course records found.\n");
        return;
    }

    printf("\n%-6s %-22s %-8s %-8s %-18s %-8s\n",
           "ID", "NAME", "CODE", "CREDITS", "TEACHER", "DEPT ID");

    for (int i = 0; i < courseCount; i++) {
        t = findEmployeeIndex(courses[i].teacher_id);
        printf("%-6d %-22.22s %-8s %-8d %-18.18s %-8d\n",
            courses[i].id, courses[i].name, courses[i].code, courses[i].credits,
            t == -1 ? "Unknown" : employees[t].name, courses[i].dept_id);
    }
}

void searchCourse(void)
{
    int id, index;

    id = getValidInt("Enter Course ID to search: ", 1, 99999);
    index = findCourseIndex(id);

    if (index == -1) {
        printf("Course not found.\n");
        return;
    }

    printf("\n");
    printCourseInfoByID(id);
}

void searchCoursesByDepartment(void)
{
    int id, found = 0;

    id = getValidInt("Enter Department ID: ", 1, 9999);

    printf("\n%-6s %-22s %-8s %-8s\n", "ID", "NAME", "CODE", "CREDITS");

    for (int i = 0; i < courseCount; i++) {
        if (courses[i].dept_id == id) {
            printf("%-6d %-22.22s %-8s %-8d\n",
                courses[i].id, courses[i].name, courses[i].code, courses[i].credits);
            found = 1;
        }
    }

    if (!found)
        printf("No courses found in this department.\n");
}

void updateCourse(void)
{
    int id, index, choice, value;
    char input[51], escaped[2 * sizeof(input) + 1], query[300];

    id = getValidInt("Enter Course ID to update: ", 1, 99999);
    index = findCourseIndex(id);

    if (index == -1) {
        printf("Course not found.\n");
        return;
    }

    do {
        printf("\n====== UPDATE COURSE ======\n");
        printf("1. Name\n2. Code\n3. Credits\n4. Teacher ID\n5. Department ID\n0. Done\n");
        printf("Enter choice: ");
        choice = readNumber();

        switch (choice) {
            case 1:
                getValidAlphaString("Enter new name: ", input, sizeof(input));
                escapeSQL(escaped, input, sizeof(escaped));
                snprintf(query, sizeof(query), "UPDATE course SET name='%s' WHERE id=%d", escaped, id);
                break;
            case 2:
                getValidText("Enter new code: ", input, 11);
                escapeSQL(escaped, input, sizeof(escaped));
                snprintf(query, sizeof(query), "UPDATE course SET code='%s' WHERE id=%d", escaped, id);
                break;
            case 3:
                value = getValidInt("Enter new credits (1 - 10): ", 1, 10);
                snprintf(query, sizeof(query), "UPDATE course SET credits=%d WHERE id=%d", value, id);
                break;
            case 4:
                value = getValidInt("Enter new Teacher ID: ", 1, 99999);
                if (findEmployeeIndex(value) == -1) {
                    printf("Teacher with ID %d not found.\n", value);
                    continue;
                }
                snprintf(query, sizeof(query), "UPDATE course SET teacher_id=%d WHERE id=%d", value, id);
                break;
            case 5:
                value = getValidInt("Enter new Department ID: ", 1, 9999);
                if (findDepartmentIndex(value) == -1) {
                    printf("Department with ID %d not found.\n", value);
                    continue;
                }
                snprintf(query, sizeof(query), "UPDATE course SET dept_id=%d WHERE id=%d", value, id);
                break;
            case 0:
                continue;
            default:
                printf("Invalid choice.\n");
                continue;
        }

        if (runQuery(query)) {
            loadCourses();
            printf("Course field updated successfully.\n");
        }
    } while (choice != 0);
}

void deleteCourse(void)
{
    int id, index;
    char query[200];

    id = getValidInt("Enter Course ID to delete: ", 1, 99999);
    index = findCourseIndex(id);

    if (index == -1) {
        printf("Course not found.\n");
        return;
    }

    snprintf(query, sizeof(query), "DELETE FROM course WHERE id=%d", id);

    if (runQuery(query)) {
        loadCourses();
        printf("Course deleted successfully.\n");
    } else {
        printf("Deletion may be blocked because students are enrolled in this course.\n");
    }
}

void courseMenu(void)
{
    int choice;

    do {
        printf("\n===== COURSE SERVICES =====\n");
        printf("1. Add Course\n2. View All Courses\n3. Search Course by ID\n");
        printf("4. Update Course\n5. Delete Course\n6. Search Courses by Department\n");
        printf("0. Back to Administration\n");
        printf("Enter choice: ");
        choice = readNumber();

        switch (choice) {
            case 1: addCourse(); break;
            case 2: viewCourses(); break;
            case 3: searchCourse(); break;
            case 4: updateCourse(); break;
            case 5: deleteCourse(); break;
            case 6: searchCoursesByDepartment(); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
}
