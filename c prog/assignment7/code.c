#include <stdio.h>
#include <stdlib.h>

#define MAX_PATIENTS 100

struct Patient {
    int id;
    char name[50];
    int age;
    char disease[50];
};

void registerPatient(struct Patient arr[], int *count) {
    if (*count >= MAX_PATIENTS) {
        printf("\nHospital capacity reached. Cannot register more patients.\n");
        return;
    }

    printf("\nEnter Patient ID: ");
    if (scanf("%d", &arr[*count].id) != 1) {
        printf("Invalid ID entry.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    printf("Enter Patient Name: ");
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

    printf("Enter Patient Age: ");
    if (scanf("%d", &arr[*count].age) != 1 || arr[*count].age <= 0) {
        printf("Invalid Age entry.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    printf("Enter Diagnosed Disease: ");
    if (fgets(arr[*count].disease, sizeof(arr[*count].disease), stdin) == NULL) {
        return;
    }

    len = 0;
    while (arr[*count].disease[len] != '\0') {
        len++;
    }
    if (len > 0 && arr[*count].disease[len - 1] == '\n') {
        arr[*count].disease[len - 1] = '\0';
    }

    (*count)++;
    printf("\nPatient registered successfully.\n");
}

void displayPatients(const struct Patient arr[], int count) {
    if (count == 0) {
        printf("\nNo patient records available.\n");
        return;
    }

    printf("\n--- Hospital Patient Directory ---\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d | Name: %s | Age: %d | Disease: %s\n", 
               arr[i].id, arr[i].name, arr[i].age, arr[i].disease);
    }
}

int findPatientIndex(const struct Patient arr[], int count, int searchId) {
    for (int i = 0; i < count; i++) {
        if (arr[i].id == searchId) {
            return i;
        }
    }
    return -1;
}

void searchPatient(const struct Patient arr[], int count) {
    if (count == 0) {
        printf("\nNo patient records available.\n");
        return;
    }

    int searchId;
    printf("\nEnter Patient ID to search: ");
    if (scanf("%d", &searchId) != 1) {
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    int index = findPatientIndex(arr, count, searchId);
    if (index != -1) {
        printf("\nPatient Found:\nID: %d | Name: %s | Age: %d | Disease: %s\n", 
               arr[index].id, arr[index].name, arr[index].age, arr[index].disease);
    } else {
        printf("\nPatient with ID %d not found.\n", searchId);
    }
}

void updatePatient(struct Patient arr[], int count) {
    if (count == 0) {
        printf("\nNo patient records available.\n");
        return;
    }

    int searchId;
    printf("\nEnter Patient ID to update: ");
    if (scanf("%d", &searchId) != 1) {
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    int index = findPatientIndex(arr, count, searchId);
    if (index == -1) {
        printf("\nPatient with ID %d not found.\n", searchId);
        return;
    }

    printf("\nEnter New Patient Age: ");
    if (scanf("%d", &arr[index].age) != 1 || arr[index].age <= 0) {
        printf("Invalid Age.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    printf("Enter New Diagnosed Disease: ");
    if (fgets(arr[index].disease, sizeof(arr[index].disease), stdin) == NULL) {
        return;
    }

    int len = 0;
    while (arr[index].disease[len] != '\0') {
        len++;
    }
    if (len > 0 && arr[index].disease[len - 1] == '\n') {
        arr[index].disease[len - 1] = '\0';
    }

    printf("\nPatient record updated successfully.\n");
}

void deletePatient(struct Patient arr[], int *count) {
    if (*count == 0) {
        printf("\nNo patient records available.\n");
        return;
    }

    int searchId;
    printf("\nEnter Patient ID to delete: ");
    if (scanf("%d", &searchId) != 1) {
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    int index = findPatientIndex(arr, *count, searchId);
    if (index == -1) {
        printf("\nPatient with ID %d not found.\n", searchId);
        return;
    }

    for (int i = index; i < *count - 1; i++) {
        arr[i] = arr[i + 1];
    }

    (*count)--;
    printf("\nPatient record removed successfully from directory.\n");
}

int main() {
    struct Patient directory[MAX_PATIENTS];
    int count = 0;
    int choice;

    do {
        printf("\n=========================================\n");
        printf("       HOSPITAL PATIENT MANAGEMENT       \n");
        printf("=========================================\n");
        printf("1. Register Patient\n");
        printf("2. Display All Records\n");
        printf("3. Search Patient by ID\n");
        printf("4. Update Patient Information\n");
        printf("5. Delete Patient Record\n");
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
                registerPatient(directory, &count);
                break;
            case 2:
                displayPatients(directory, count);
                break;
            case 3:
                searchPatient(directory, count);
                break;
            case 4:
                updatePatient(directory, count);
                break;
            case 5:
                deletePatient(directory, &count);
                break;
            case 6:
                printf("\nExiting Management System. Goodbye!\n");
                break;
            default:
                printf("\nInvalid option! Try again.\n");
        }
    } while (choice != 6);

    return 0;
}