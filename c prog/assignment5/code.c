#include <stdio.h>
#include <stdlib.h>

void calculateStatistics(const int *marks, int n) {
    if (n <= 0) {
        return;
    }

    int total = 0;
    int highest = marks[0];
    int lowest = marks[0];

    for (int i = 0; i < n; i++) {
        total += marks[i];
        if (marks[i] > highest) {
            highest = marks[i];
        }
        if (marks[i] < lowest) {
            lowest = marks[i];
        }
    }

    float average = (float)total / n;

    printf("\n--- Performance Statistics ---\n");
    printf("Total Marks:   %d\n", total);
    printf("Average Marks: %.2f\n", average);
    printf("Highest Mark:  %d\n", highest);
    printf("Lowest Mark:   %d\n", lowest);
}

int main() {
    int n;
    int *marks = NULL;

    printf("=========================================\n");
    printf("        DYNAMIC ARRAY MANAGEMENT         \n");
    printf("=========================================\n");

    while (1) {
        printf("Enter the number of students: ");
        if (scanf("%d", &n) == 1 && n > 0) {
            break;
        }
        printf("Invalid input. Please enter a positive integer.\n");
        while (getchar() != '\n');
    }

    marks = (int *)malloc(n * sizeof(int));
    if (marks == NULL) {
        printf("Memory allocation failed. Exiting program.\n");
        return 1;
    }

    printf("\nEnter marks for %d students:\n", n);
    for (int i = 0; i < n; i++) {
        while (1) {
            printf("Student %d Marks (0 - 100): ", i + 1);
            if (scanf("%d", &marks[i]) == 1 && marks[i] >= 0 && marks[i] <= 100) {
                break;
            }
            printf("Invalid entry. Marks must be between 0 and 100.\n");
            while (getchar() != '\n');
        }
    }

    printf("\n--- Stored Student Marks ---\n");
    for (int i = 0; i < n; i++) {
        printf("Student %d: %d\n", i + 1, marks[i]);
    }

    calculateStatistics(marks, n);

    free(marks);
    marks = NULL;

    printf("\nDynamic memory successfully released. Program terminating cleanly.\n");
    return 0;
}