#include <stdio.h>
#include <stdlib.h>

#define MAX_STUDENTS 100

struct Student {
    int id;
    char name[50];
    float gpa;
};

void addRecord(struct Student arr[], int *count) {
    if (*count >= MAX_STUDENTS) {
        printf("\nSystem database is full.\n");
        return;
    }
    
    printf("\nEnter Student ID: ");
    if (scanf("%d", &arr[*count].id) != 1) {
        printf("Invalid ID entry.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    printf("Enter Student Name: ");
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

    printf("Enter Student GPA: ");
    if (scanf("%f", &arr[*count].gpa) != 1) {
        printf("Invalid GPA entry.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    (*count)++;
    printf("\nRecord added successfully.\n");
}

void displayRecords(const struct Student arr[], int count) {
    if (count == 0) {
        printf("\nNo student records found.\n");
        return;
    }
    
    printf("\n--- Current Student Records ---\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d | Name: %s | GPA: %.2f\n", arr[i].id, arr[i].name, arr[i].gpa);
    }
}

int findRecordIndex(const struct Student arr[], int count, int searchId) {
    for (int i = 0; i < count; i++) {
        if (arr[i].id == searchId) {
            return i;
        }
    }
    return -1;
}

void searchRecord(const struct Student arr[], int count) {
    if (count == 0) {
        printf("\nNo student records found.\n");
        return;
    }

    int searchId;
    printf("\nEnter Student ID to search: ");
    if (scanf("%d", &searchId) != 1) {
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    int index = findRecordIndex(arr, count, searchId);
    if (index != -1) {
        printf("\nRecord Found:\nID: %d | Name: %s | GPA: %.2f\n", arr[index].id, arr[index].name, arr[index].gpa);
    } else {
        printf("\nStudent with ID %d not found.\n", searchId);
    }
}

void updateRecord(struct Student arr[], int count) {
    if (count == 0) {
        printf("\nNo student records found.\n");
        return;
    }

    int searchId;
    printf("\nEnter Student ID to update: ");
    if (scanf("%d", &searchId) != 1) {
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    int index = findRecordIndex(arr, count, searchId);
    if (index == -1) {
        printf("\nStudent with ID %d not found.\n", searchId);
        return;
    }

    printf("\nEnter New Name: ");
    if (fgets(arr[index].name, sizeof(arr[index].name), stdin) == NULL) {
        return;
    }
    
    int len = 0;
    while (arr[index].name[len] != '\0') {
        len++;
    }
    if (len > 0 && arr[index].name[len - 1] == '\n') {
        arr[index].name[len - 1] = '\0';
    }

    printf("Enter New GPA: ");
    if (scanf("%f", &arr[index].gpa) != 1) {
        printf("Invalid GPA entry.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    printf("\nRecord updated successfully.\n");
}

void deleteRecord(struct Student arr[], int *count) {
    if (*count == 0) {
        printf("\nNo student records found.\n");
        return;
    }

    int searchId;
    printf("\nEnter Student ID to delete: ");
    if (scanf("%d", &searchId) != 1) {
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    int index = findRecordIndex(arr, *count, searchId);
    if (index == -1) {
        printf("\nStudent with ID %d not found.\n", searchId);
        return;
    }

    for (int i = index; i < *count - 1; i++) {
        arr[i] = arr[i + 1];
    }
    
    (*count)--;
    printf("\nRecord deleted successfully.\n");
}

int main() {
    struct Student database[MAX_STUDENTS];
    int count = 0;
    int choice;

    do {
        printf("\n=========================================\n");
        printf("    STUDENT RECORD MANAGEMENT SYSTEM     \n");
        printf("=========================================\n");
        printf("1. Add Student Record\n");
        printf("2. Display All Records\n");
        printf("3. Search Record by ID\n");
        printf("4. Update Record by ID\n");
        printf("5. Delete Record by ID\n");
        printf("6. Exit\n");
        printf("=========================================\n");
        printf("Enter your choice (1-6): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a valid number.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                addRecord(database, &count);
                break;
            case 2:
                displayRecords(database, count);
                break;
            case 3:
                searchRecord(database, count);
                break;
            case 4:
                updateRecord(database, count);
                break;
            case 5:
                deleteRecord(database, &count);
                break;
            case 6:
                printf("\nExiting Database System. Goodbye!\n");
                break;
            default:
                printf("\nInvalid option! Try again.\n");
        }
    } while (choice != 6);

    return 0;
}