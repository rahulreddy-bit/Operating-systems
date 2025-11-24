#include <stdio.h>
#include <stdlib.h>

struct Employee {
    int id;
    char name[30];
    float salary;
};

int main() {
    FILE *fp;
    struct Employee emp;
    int choice, id;
    long pos;

    fp = fopen("employee.dat", "rb+");   // open for read/write
    if (fp == NULL) {
        fp = fopen("employee.dat", "wb+"); // create new file
        if (fp == NULL) {
            printf("Cannot open file!\n");
            exit(1);
        }
    }

    while (1) {
        printf("\n--- Random Access Employee File System ---\n");
        printf("1. Add Employee\n");
        printf("2. Display Employee by ID\n");
        printf("3. Display All Employees\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            printf("Enter Employee ID: ");
            scanf("%d", &emp.id);
            printf("Enter Name: ");
            scanf("%s", emp.name);
            printf("Enter Salary: ");
            scanf("%f", &emp.salary);

            // Move file pointer to correct position: (id - 1) * record size
            pos = (emp.id - 1) * sizeof(struct Employee);
            fseek(fp, pos, SEEK_SET);

            fwrite(&emp, sizeof(struct Employee), 1, fp);
            printf("Employee Added Successfully!\n");
            break;

        case 2:
            printf("Enter Employee ID to search: ");
            scanf("%d", &id);

            pos = (id - 1) * sizeof(struct Employee);
            fseek(fp, pos, SEEK_SET);

            fread(&emp, sizeof(struct Employee), 1, fp);

            if (emp.id == 0)
                printf("No employee with that ID.\n");
            else {
                printf("\nEmployee Details:\n");
                printf("ID: %d\nName: %s\nSalary: %.2f\n",
                       emp.id, emp.name, emp.salary);
            }
            break;

        case 3:
            rewind(fp);
            printf("\nAll Employees:\n");
            while (fread(&emp, sizeof(struct Employee), 1, fp)) {
                if (emp.id != 0)
                    printf("ID: %d  Name: %s  Salary: %.2f\n",
                           emp.id, emp.name, emp.salary);
            }
            break;

        case 4:
            fclose(fp);
            exit(0);

        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}

