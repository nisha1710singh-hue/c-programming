#include <stdio.h>
#include <stdlib.h>

void displayArray(const int *arr, int count) {
    if (count == 0) {
        printf("\nArray is empty.\n");
        return;
    }
    printf("\nArray Elements: ");
    for (int i = 0; i < count; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int linearSearch(const int *arr, int count, int target, int *comparisons) {
    *comparisons = 0;
    for (int i = 0; i < count; i++) {
        (*comparisons)++;
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

int binarySearch(const int *arr, int count, int target, int *comparisons) {
    *comparisons = 0;
    int low = 0;
    int high = count - 1;

    while (low <= high) {
        (*comparisons)++;
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

void sortArray(int *arr, int count) {
    int temp;
    int swapped;
    for (int i = 0; i < count - 1; i++) {
        swapped = 0;
        for (int j = 0; j < count - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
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
}

int main() {
    int capacity = 4;
    int count = 0;
    int *arr = (int *)malloc(capacity * sizeof(int));
    int choice, value, index, target;
    int linComps, binComps, searchIdx;
    int insertCount;

    if (arr == NULL) {
        return 1;
    }

    do {
        printf("\n=========================================\n");
        printf("        DYNAMIC ARRAY OPERATIONS         \n");
        printf("=========================================\n");
        printf("1. Insert Elements (Bulk)\n");
        printf("2. Delete Element by Index\n");
        printf("3. Update Element by Index\n");
        printf("4. Display Array\n");
        printf("5. Compare Search Performance (Linear vs Binary)\n");
        printf("6. Exit\n");
        printf("=========================================\n");
        printf("Current Size: %d | Capacity: %d\n", count, capacity);
        printf("Enter your choice (1-6): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice input.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                printf("How many elements do you want to insert? ");
                if (scanf("%d", &insertCount) != 1 || insertCount <= 0) {
                    printf("Invalid count layout.\n");
                    while (getchar() != '\n');
                    break;
                }
                while (getchar() != '\n');

                for (int i = 0; i < insertCount; i++) {
                    if (count >= capacity) {
                        capacity *= 2;
                        int *temp = (int *)realloc(arr, capacity * sizeof(int));
                        if (temp == NULL) {
                            printf("Memory reallocation failed.\n");
                            free(arr);
                            return 1;
                        }
                        arr = temp;
                        printf("\n[Resize] Array boundary adjusted. New Capacity: %d\n", capacity);
                    }
                    printf("Enter element %d value: ", count + 1);
                    while (scanf("%d", &value) != 1) {
                        printf("Invalid input. Enter an integer: ");
                        while (getchar() != '\n');
                    }
                    while (getchar() != '\n');
                    arr[count] = value;
                    count++;
                }
                printf("All elements inserted successfully.\n");
                break;

            case 2:
                if (count == 0) {
                    printf("\nArray is empty. Nothing to delete.\n");
                    break;
                }
                printf("Enter target index to delete (0 to %d): ", count - 1);
                if (scanf("%d", &index) != 1 || index < 0 || index >= count) {
                    printf("Invalid index.\n");
                    while (getchar() != '\n');
                    break;
                }
                while (getchar() != '\n');
                for (int i = index; i < count - 1; i++) {
                    arr[i] = arr[i + 1];
                }
                count--;
                printf("Element deleted successfully.\n");
                break;

            case 3:
                if (count == 0) {
                    printf("\nArray is empty. Modification blocked.\n");
                    break;
                }
                printf("Enter target index to update (0 to %d): ", count - 1);
                if (scanf("%d", &index) != 1 || index < 0 || index >= count) {
                    printf("Invalid index.\n");
                    while (getchar() != '\n');
                    break;
                }
                while (getchar() != '\n');
                
                printf("Enter new value: ");
                while (scanf("%d", &value) != 1) {
                    printf("Invalid input. Enter an integer value: ");
                    while (getchar() != '\n');
                }
                while (getchar() != '\n');
                
                arr[index] = value;
                printf("Element updated successfully.\n");
                break;

            case 4:
                displayArray(arr, count);
                break;

            case 5:
                if (count == 0) {
                    printf("\nArray must contain elements to execute a search match.\n");
                    break;
                }
                printf("Enter value to search for performance analysis: ");
                if (scanf("%d", &target) != 1) {
                    while (getchar() != '\n');
                    break;
                }
                while (getchar() != '\n');

                linearSearch(arr, count, target, &linComps);

                sortArray(arr, count);
                printf("\n[System Notification] Array sorted to satisfy Binary Search constraints.\n");
                displayArray(arr, count);

                searchIdx = binarySearch(arr, count, target, &binComps);

                printf("\n--- Search Comparison Results ---\n");
                if (searchIdx != -1) {
                    printf("Target found in structural records.\n");
                } else {
                    printf("Target not found in data lines.\n");
                }
                printf("Linear Search Comparisons: %d\n", linComps);
                printf("Binary Search Comparisons: %d\n", binComps);
                break;

            case 6:
                printf("\nExiting System Terminal. Cleaning up workspace allocations.\n");
                break;

            default:
                printf("\nInvalid option! Try again.\n");
        }
    } while (choice != 6);

    free(arr);
    arr = NULL;
    return 0;
}