
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

struct Department
{
    int department_id;
    char department_name[50];
    char contact_number[11];
    int department_code;
    char email[50];
    int hod_id;
};

struct Department d[MAX];
int count = 0;

void addDepartment();
void displayDepartment();
void searchDepartment();
void updateDepartment();
void deleteDepartment();

int findDepartmentIndex(int id)
{
    for (int i = 0; i < count; i++)
    {
        if (d[i].department_id == id)
            return i;
    }

    return -1;
}

int validContact(char contact[])
{
    if (strlen(contact) != 10)
        return 0;

    for (int i = 0; i < 10; i++)
    {
        if (!isdigit((unsigned char)contact[i]))
            return 0;
    }

    return 1;
}

int validName(char name[])
{
    for (int i = 0; name[i] != '\0'; i++)
    {
        if (!isalpha((unsigned char)name[i]) && name[i] != ' ')
            return 0;
    }

    return 1;
}

void addDepartment()
{
    int id;

    if (count == MAX)
    {
        printf("\nDepartment storage is full!\n");
        return;
    }

    printf("\nEnter Department ID: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid Department ID!\n");
        return;
    }

    if (id <= 0 || findDepartmentIndex(id) != -1)
    {
        printf("Invalid or already existing Department ID!\n");
        return;
    }

    d[count].department_id = id;

    printf("Enter Department Name: ");
    scanf(" %49[^\n]", d[count].department_name);

    if (!validName(d[count].department_name))
    {
        printf("Invalid Department Name!\n");
        return;
    }

    do
    {
        printf("Enter 10-digit Contact Number: ");
        scanf("%10s", d[count].contact_number);

        if (!validContact(d[count].contact_number))
            printf("Invalid Contact Number!\n");

    } while (!validContact(d[count].contact_number));

    printf("Enter Department Code: ");

    if (scanf("%d", &d[count].department_code) != 1)
    {
        printf("Invalid Department Code!\n");
        return;
    }

    printf("Enter Email: ");
    scanf("%49s", d[count].email);

    printf("Enter HOD ID: ");

    if (scanf("%d", &d[count].hod_id) != 1)
    {
        printf("Invalid HOD ID!\n");
        return;
    }

    count++;

    printf("\nDepartment Added Successfully!\n");
}

void displayDepartment()
{
    if (count == 0)
    {
        printf("\nNo Department Records Found!\n");
        return;
    }

    printf("\n%-8s %-20s %-12s %-10s %-25s %-8s\n",
           "ID", "NAME", "CONTACT", "CODE", "EMAIL", "HOD ID");

    for (int i = 0; i < count; i++)
    {
        printf("%-8d %-20.20s %-12s %-10d %-25.25s %-8d\n",
               d[i].department_id,
               d[i].department_name,
               d[i].contact_number,
               d[i].department_code,
               d[i].email,
               d[i].hod_id);
    }
}

void searchDepartment()
{
    int id, index;

    printf("\nEnter Department ID to Search: ");
    scanf("%d", &id);

    index = findDepartmentIndex(id);

    if (index == -1)
    {
        printf("\nDepartment Not Found!\n");
        return;
    }

    printf("\n----- Department Details -----\n");

    printf("Department ID   : %d\n", d[index].department_id);
    printf("Department Name : %s\n", d[index].department_name);
    printf("Contact Number  : %s\n", d[index].contact_number);
    printf("Department Code : %d\n", d[index].department_code);
    printf("Email           : %s\n", d[index].email);
    printf("HOD ID          : %d\n", d[index].hod_id);
}

void updateDepartment()
{
    int id, index, choice, value;
    char input[101];

    printf("\nEnter Department ID to Update: ");
    scanf("%d", &id);

    index = findDepartmentIndex(id);

    if (index == -1)
    {
        printf("\nDepartment Not Found!\n");
        return;
    }

    do
    {
        printf("\n===== UPDATE DEPARTMENT =====\n");
        printf("1. Department Name\n");
        printf("2. Contact Number\n");
        printf("3. Department Code\n");
        printf("4. Email\n");
        printf("5. HOD ID\n");
        printf("0. Done\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter New Department Name: ");
                scanf(" %49[^\n]", input);

                if (!validName(input))
                {
                    printf("Invalid Department Name!\n");
                    break;
                }

                strcpy(d[index].department_name, input);
                printf("Department Name Updated Successfully!\n");
                break;

            case 2:
                do
                {
                    printf("Enter New Contact Number: ");
                    scanf("%10s", input);

                    if (!validContact(input))
                        printf("Invalid Contact Number!\n");

                } while (!validContact(input));

                strcpy(d[index].contact_number, input);
                printf("Contact Number Updated Successfully!\n");
                break;

            case 3:
                printf("Enter New Department Code: ");
                scanf("%d", &value);

                d[index].department_code = value;
                printf("Department Code Updated Successfully!\n");
                break;

            case 4:
                printf("Enter New Email: ");
                scanf("%49s", d[index].email);

                printf("Email Updated Successfully!\n");
                break;

            case 5:
                printf("Enter New HOD ID: ");
                scanf("%d", &d[index].hod_id);

                printf("HOD ID Updated Successfully!\n");
                break;

            case 0:
                printf("\nUpdate Completed!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 0);
}

void deleteDepartment()
{
    int id, index;

    printf("\nEnter Department ID to Delete: ");
    scanf("%d", &id);

    index = findDepartmentIndex(id);

    if (index == -1)
    {
        printf("\nDepartment Not Found!\n");
        return;
    }

    for (int i = index; i < count - 1; i++)
    {
        d[i] = d[i + 1];
    }

    count--;

    printf("\nDepartment Deleted Successfully!\n");
}
