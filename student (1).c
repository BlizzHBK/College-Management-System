struct Student {
    int id;
    char name[51];
    int age;
    char gender[10];
    char contact[11];
    char email[51];
    int course_id;
    char address[101];
};

struct Student students[MAX_RECORDS];
int studentCount = 0;

int findStudentIndex(int id)
{
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id)
            return i;
    }
    return -1;
}

void loadStudents(void)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    studentCount = 0;

    if (!runQuery("SELECT id, name, age, gender, contact, email, course_id, address FROM student ORDER BY id"))
        return;

    result = mysql_store_result(conn);
    if (result == NULL) {
        printf("Could not read students: %s\n", mysql_error(conn));
        return;
    }

    while ((row = mysql_fetch_row(result)) != NULL && studentCount < MAX_RECORDS) {
        struct Student *s = &students[studentCount];

        s->id = atoi(row[0] ? row[0] : "0");
        snprintf(s->name, sizeof(s->name), "%s", row[1] ? row[1] : "");
        s->age = row[2] ? atoi(row[2]) : 0;
        snprintf(s->gender, sizeof(s->gender), "%s", row[3] ? row[3] : "");
        snprintf(s->contact, sizeof(s->contact), "%s", row[4] ? row[4] : "");
        snprintf(s->email, sizeof(s->email), "%s", row[5] ? row[5] : "");
        s->course_id = row[6] ? atoi(row[6]) : 0;
        snprintf(s->address, sizeof(s->address), "%s", row[7] ? row[7] : "");
        studentCount++;
    }

    mysql_free_result(result);
}

void addStudent(void)
{
    struct Student s;
    char nameEsc[2 * sizeof(s.name) + 1];
    char emailEsc[2 * sizeof(s.email) + 1];
    char addressEsc[2 * sizeof(s.address) + 1];
    char query[800];

    if (studentCount >= MAX_RECORDS) {
        printf("Student list is full (maximum %d in the display cache).\n", MAX_RECORDS);
        return;
    }

    s.id = getValidInt("Enter Student ID (1 - 99999): ", 1, 99999);

    if (findStudentIndex(s.id) != -1) {
        printf("Student ID already exists.\n");
        return;
    }

    getValidAlphaString("Enter Name: ", s.name, sizeof(s.name));
    s.age = getValidInt("Enter Age (15 - 100): ", 15, 100);
    getValidGender(s.gender);
    getValidContact("Enter Contact (10 digits): ", s.contact);
    getValidEmail("Enter Email: ", s.email, sizeof(s.email));
    s.course_id = getValidInt("Enter Course ID: ", 1, 99999);

    if (findCourseIndex(s.course_id) == -1) {
        printf("Course with ID %d not found.\n", s.course_id);
        return;
    }

    getValidText("Enter Address: ", s.address, sizeof(s.address));

    escapeSQL(nameEsc, s.name, sizeof(nameEsc));
    escapeSQL(emailEsc, s.email, sizeof(emailEsc));
    escapeSQL(addressEsc, s.address, sizeof(addressEsc));

    snprintf(query, sizeof(query),
        "INSERT INTO student (id,name,age,gender,contact,email,course_id,address) "
        "VALUES (%d,'%s',%d,'%s','%s','%s',%d,'%s')",
        s.id, nameEsc, s.age, s.gender, s.contact, emailEsc, s.course_id, addressEsc);

    if (runQuery(query)) {
        loadStudents();
        printf("Student added successfully.\n");
    }
}

void viewStudents(void)
{
    if (studentCount == 0) {
        printf("No student records found.\n");
        return;
    }

    printf("\n%-6s %-20s %-5s %-8s %-12s %-24s %-8s\n",
           "ID", "NAME", "AGE", "GENDER", "CONTACT", "EMAIL", "COURSE");

    for (int i = 0; i < studentCount; i++) {
        printf("%-6d %-20.20s %-5d %-8s %-12s %-24.24s %-8d\n",
            students[i].id, students[i].name, students[i].age, students[i].gender,
            students[i].contact, students[i].email, students[i].course_id);
    }
}

void showStudent(int index)
{
    printf("\nID       : %d\n", students[index].id);
    printf("Name     : %s\n", students[index].name);
    printf("Age      : %d\n", students[index].age);
    printf("Gender   : %s\n", students[index].gender);
    printf("Contact  : %s\n", students[index].contact);
    printf("Email    : %s\n", students[index].email);
    printf("Address  : %s\n", students[index].address);
    printCourseInfoByID(students[index].course_id);
}

void searchStudent(void)
{
    int id, index;

    id = getValidInt("Enter Student ID to search: ", 1, 99999);
    index = findStudentIndex(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    showStudent(index);
}

void searchStudentsByCourse(void)
{
    int id, found = 0;

    id = getValidInt("Enter Course ID to list its students: ", 1, 99999);

    for (int i = 0; i < studentCount; i++) {
        if (students[i].course_id == id) {
            showStudent(i);
            found = 1;
        }
    }

    if (!found)
        printf("No students found in this course.\n");
}

void updateStudent(void)
{
    int id, index, choice, value;
    char input[101], escaped[2 * sizeof(input) + 1], query[500];

    id = getValidInt("Enter Student ID to update: ", 1, 99999);
    index = findStudentIndex(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    do {
        printf("\n====== UPDATE STUDENT ======\n");
        printf("1. Name\n2. Age\n3. Gender\n4. Contact\n5. Email\n6. Course ID\n7. Address\n0. Done\n");
        printf("Enter choice: ");
        choice = readNumber();

        switch (choice) {
            case 1:
                getValidAlphaString("Enter new name: ", input, 51);
                escapeSQL(escaped, input, sizeof(escaped));
                snprintf(query, sizeof(query), "UPDATE student SET name='%s' WHERE id=%d", escaped, id);
                break;
            case 2:
                value = getValidInt("Enter new age (15 - 100): ", 15, 100);
                snprintf(query, sizeof(query), "UPDATE student SET age=%d WHERE id=%d", value, id);
                break;
            case 3:
                getValidGender(input);
                snprintf(query, sizeof(query), "UPDATE student SET gender='%s' WHERE id=%d", input, id);
                break;
            case 4:
                getValidContact("Enter new contact (10 digits): ", input);
                snprintf(query, sizeof(query), "UPDATE student SET contact='%s' WHERE id=%d", input, id);
                break;
            case 5:
                getValidEmail("Enter new email: ", input, 51);
                escapeSQL(escaped, input, sizeof(escaped));
                snprintf(query, sizeof(query), "UPDATE student SET email='%s' WHERE id=%d", escaped, id);
                break;
            case 6:
                value = getValidInt("Enter new Course ID: ", 1, 99999);
                if (findCourseIndex(value) == -1) {
                    printf("Course with ID %d not found.\n", value);
                    continue;
                }
                snprintf(query, sizeof(query), "UPDATE student SET course_id=%d WHERE id=%d", value, id);
                break;
            case 7:
                getValidText("Enter new address: ", input, 101);
                escapeSQL(escaped, input, sizeof(escaped));
                snprintf(query, sizeof(query), "UPDATE student SET address='%s' WHERE id=%d", escaped, id);
                break;
            case 0:
                continue;
            default:
                printf("Invalid choice.\n");
                continue;
        }

        if (runQuery(query)) {
            loadStudents();
            printf("Student field updated successfully.\n");
        }
    } while (choice != 0);
}

void deleteStudent(void)
{
    int id, index;
    char query[200];

    id = getValidInt("Enter Student ID to delete: ", 1, 99999);
    index = findStudentIndex(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    snprintf(query, sizeof(query), "DELETE FROM student WHERE id=%d", id);

    if (runQuery(query)) {
        loadStudents();
        printf("Student deleted successfully.\n");
    }
}

void studentMenu(void)
{
    int choice;

    do {
        printf("\n===== STUDENT SERVICES =====\n");
        printf("1. Add Student\n2. View All Students\n3. Search Student by ID\n");
        printf("4. Update Student\n5. Delete Student\n6. Search Students by Course\n");
        printf("0. Back to Administration\n");
        printf("Enter choice: ");
        choice = readNumber();

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: searchStudentsByCourse(); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
}
