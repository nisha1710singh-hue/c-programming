#include <stdio.h>
#include <stdlib.h>

#define MAX_EMPLOYEES 100

struct Employee {
    int id;
    char name[50];
    float basicSalary;
    float hra;
    float da;
    float tax;
    float grossSalary;
    float netSalary;
};

void addEmployee(struct Employee arr[], int *count) {
    if (*count >= MAX_EMPLOYEES) {
        printf("\nSystem database is full. Cannot add more employees.\n");
        return;
    }

    printf("\nEnter Employee ID: ");
    if (scanf("%d", &arr[*count].id) != 1) {
        printf("Invalid ID entry.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    printf("Enter Employee Name: ");
    if (fgets(arr[*count].name, sizeof(arr[*count].name), stdin) == NULL) {
        return;
    }

    int len = 0;
    while (arr[*count].name[len] != '\0') {
        len++;
    }
    if (len > 0 && arr[*count].name[len - 1] == '\n') {
        arr[*count].name[len - 1] = '\0';
    }

    printf("Enter Basic Salary: ");
    if (scanf("%f", &arr[*count].basicSalary) != 1 || arr[*count].basicSalary < 0) {
        printf("Invalid salary entry.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    arr[*count].hra = arr[*count].basicSalary * 0.20f;
    arr[*count].da = arr[*count].basicSalary * 0.50f;
    arr[*count].grossSalary = arr[*count].basicSalary + arr[*count].hra + arr[*count].da;
    arr[*count].tax = arr[*count].grossSalary * 0.10f;
    arr[*count].netSalary = arr[*count].grossSalary - arr[*count].tax;

    (*count)++;
    printf("\nEmployee recorded and payroll calculated successfully.\n");
}

void displayPayroll(const struct Employee arr[], int count) {
    if (count == 0) {
        printf("\nNo employee records found.\n");
        return;
    }

    printf("\n--- Employee Payroll Report ---\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d | Name: %s | Basic: $%.2f | HRA: $%.2f | DA: $%.2f | Tax: $%.2f | Gross: $%.2f | Net: $%.2f\n", 
               arr[i].id, arr[i].name, arr[i].basicSalary, arr[i].hra, arr[i].da, arr[i].tax, arr[i].grossSalary, arr[i].netSalary);
    }
}

void sortEmployeesBySalary(struct Employee arr[], int count) {
    if (count < 2) {
        return;
    }

    struct Employee temp;
    int swapped;

    for (int i = 0; i < count - 1; i++) {
        swapped = 0;
        for (int j = 0; j < count - i - 1; j++) {
            if (arr[j].netSalary < arr[j + 1].netSalary) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (swapped == 0) {
            break;
        }
    }
    printf("\nEmployees sorted by Net Salary in descending order.\n");
    displayPayroll(arr, count);
}

int main() {
    struct Employee staff[MAX_EMPLOYEES];
    int count = 0;
    int choice;

    do {
        printf("\n=========================================\n");
        printf("         EMPLOYEE PAYROLL SYSTEM         \n");
        printf("=========================================\n");
        printf("1. Add Employee & Compute Payroll\n");
        printf("2. Display Payroll Report\n");
        printf("3. Sort Employees by Net Salary\n");
        printf("4. Exit\n");
        printf("=========================================\n");
        printf("Enter your choice (1-4): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a valid number.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                addEmployee(staff, &count);
                break;
            case 2:
                displayPayroll(staff, count);
                break;
            case 3:
                sortEmployeesBySalary(staff, count);
                break;
            case 4:
                printf("\nExiting Payroll System. Goodbye!\n");
                break;
            default:
                printf("\nInvalid option! Try again.\n");
        }
    } while (choice != 4);

    return 0;
}