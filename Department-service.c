

struct Department {
    int deptid;
    char depname[51];
    char hod[51];
    char contact[16];
};

struct Department departments[MAX_RECORDS];
int departmentCount = 0;


int findDepartmentIndex(int id)
{
    for (int i = 0; i < departmentCount; i++) {
        if (departments[i].deptid == id)
            return i;
    }

    return -1;
}


void loadDepartments(void)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    departmentCount = 0;

    if (!runQuery(
        "SELECT deptid, depname, hod, contact "
        "FROM department ORDER BY deptid"))
        return;

    result = mysql_store_result(conn);

    if (result == NULL) {
        printf("Could not read departments: %s\n",
               mysql_error(conn));
        return;
    }

    while ((row = mysql_fetch_row(result)) != NULL
           && departmentCount < MAX_RECORDS) {

        struct Department *d =
            &departments[departmentCount];

        d->deptid = atoi(row[0] ? row[0] : "0");

        snprintf(d->depname, sizeof(d->depname),
                 "%s", row[1] ? row[1] : "");

        snprintf(d->hod, sizeof(d->hod),
                 "%s", row[2] ? row[2] : "");

        snprintf(d->contact, sizeof(d->contact),
                 "%s", row[3] ? row[3] : "");

        departmentCount++;
    }

    mysql_free_result(result);
}


void addDepartment(void)
{
    struct Department d;

    char nameEsc[2 * sizeof(d.depname) + 1];
    char hodEsc[2 * sizeof(d.hod) + 1];
    char contactEsc[2 * sizeof(d.contact) + 1];

    char query[600];

    if (departmentCount >= MAX_RECORDS) {
        printf("Department record limit reached.\n");
        return;
    }

    printf("Enter Department ID: ");
    d.deptid = readNumber();

    if (d.deptid <= 0 ||
        findDepartmentIndex(d.deptid) != -1) {

        printf("Invalid or already-existing Department ID.\n");
        return;
    }

    printf("Enter Department Name: ");
    readLine(d.depname, sizeof(d.depname));

    printf("Enter HOD Name: ");
    readLine(d.hod, sizeof(d.hod));

    printf("Enter Contact Number: ");
    readLine(d.contact, sizeof(d.contact));

    if (d.depname[0] == '\0' ||
        d.hod[0] == '\0' ||
        d.contact[0] == '\0') {

        printf("All fields are required.\n");
        return;
    }

    escapeSQL(nameEsc, d.depname, sizeof(nameEsc));
    escapeSQL(hodEsc, d.hod, sizeof(hodEsc));
    escapeSQL(contactEsc, d.contact, sizeof(contactEsc));

    snprintf(query, sizeof(query),
        "INSERT INTO department "
        "(deptid, depname, hod, contact) "
        "VALUES (%d, '%s', '%s', '%s')",
        d.deptid, nameEsc, hodEsc, contactEsc);

    if (runQuery(query)) {
        loadDepartments();
        printf("Department added successfully.\n");
    }
}


void viewDepartments(void)
{
    if (departmentCount == 0) {
        printf("No department records found.\n");
        return;
    }

    printf("\n%-8s %-25s %-25s %-16s\n",
           "ID", "DEPARTMENT NAME", "HOD", "CONTACT");

    for (int i = 0; i < departmentCount; i++) {

        printf("%-8d %-25.25s %-25.25s %-16s\n",
               departments[i].deptid,
               departments[i].depname,
               departments[i].hod,
               departments[i].contact);
    }
}


void searchDepartment(void)
{
    int id, index;

    printf("Enter Department ID to search: ");
    id = readNumber();

    index = findDepartmentIndex(id);

    if (index == -1) {
        printf("Department not found.\n");
        return;
    }

    printf("\nDepartment ID   : %d\n",
           departments[index].deptid);

    printf("Department Name : %s\n",
           departments[index].depname);

    printf("HOD Name        : %s\n",
           departments[index].hod);

    printf("Contact Number  : %s\n",
           departments[index].contact);
}


void updateDepartment(void)
{
    int id, index, choice;

    char input[51];
    char contact[16];
    char escaped[103];
    char query[600];

    printf("Enter Department ID to update: ");
    id = readNumber();

    index = findDepartmentIndex(id);

    if (index == -1) {
        printf("Department not found.\n");
        return;
    }

    do {
        printf("\n====== UPDATE DEPARTMENT ======\n");
        printf("1. Department Name\n");
        printf("2. HOD Name\n");
        printf("3. Contact Number\n");
        printf("0. Done\n");

        printf("Enter choice: ");
        choice = readNumber();

        switch (choice) {

            case 1:

                printf("Enter new Department Name: ");
                readLine(input, sizeof(input));

                if (input[0] == '\0') {
                    printf("Department name cannot be empty.\n");
                    continue;
                }

                escapeSQL(escaped, input, sizeof(escaped));

                snprintf(query, sizeof(query),
                    "UPDATE department SET depname='%s' "
                    "WHERE deptid=%d",
                    escaped, id);

                break;

            case 2:

                printf("Enter new HOD Name: ");
                readLine(input, sizeof(input));

                if (input[0] == '\0') {
                    printf("HOD name cannot be empty.\n");
                    continue;
                }

                escapeSQL(escaped, input, sizeof(escaped));

                snprintf(query, sizeof(query),
                    "UPDATE department SET hod='%s' "
                    "WHERE deptid=%d",
                    escaped, id);

                break;

            case 3:

                printf("Enter new Contact Number: ");
                readLine(contact, sizeof(contact));

                if (contact[0] == '\0') {
                    printf("Contact number cannot be empty.\n");
                    continue;
                }

                escapeSQL(escaped, contact, sizeof(escaped));

                snprintf(query, sizeof(query),
                    "UPDATE department SET contact='%s' "
                    "WHERE deptid=%d",
                    escaped, id);

                break;

            case 0:
                continue;

            default:
                printf("Invalid choice.\n");
                continue;
        }

        if (runQuery(query)) {
            loadDepartments();
            printf("Department field updated successfully.\n");
        }

    } while (choice != 0);
}


void deleteDepartment(void)
{
    int id, index;

    char query[200];

    printf("Enter Department ID to delete: ");
    id = readNumber();

    index = findDepartmentIndex(id);

    if (index == -1) {
        printf("Department not found.\n");
        return;
    }

    snprintf(query, sizeof(query),
        "DELETE FROM department WHERE deptid=%d", id);

    if (runQuery(query)) {

        loadDepartments();

        printf("Department deleted successfully.\n");
    }
    else {
        printf("Unable to delete department.\n");

        printf("Check whether employees or courses "
               "are assigned to this department.\n");
    }
}


void departmentMenu(void)
{
    int choice;

    do {
        printf("\n===== DEPARTMENT SERVICES =====\n");

        printf("1. Add Department\n");
        printf("2. View All Departments\n");
        printf("3. Search Department by ID\n");
        printf("4. Update Department\n");
        printf("5. Delete Department\n");
        printf("0. Back to Administration\n");

        printf("Enter choice: ");
        choice = readNumber();

        switch (choice) {

            case 1:
                addDepartment();
                break;

            case 2:
                viewDepartments();
                break;

            case 3:
                searchDepartment();
                break;

            case 4:
                updateDepartment();
                break;

            case 5:
                deleteDepartment();
                break;

            case 0:
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 0);
}
