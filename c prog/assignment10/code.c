#include <stdio.h>
#include <stdlib.h>

void displayArray(const int arr[], int count) {
    for (int i = 0; i < count; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void findExtremes(const int arr[], int count) {
    if (count < 2) {
        printf("\nInsufficient elements to calculate extremes.\n");
        return;
    }

    int largest = arr[0], secondLargest = -2147483648;
    int smallest = arr[0], secondSmallest = 2147483647;

    for (int i = 1; i < count; i++) {
        if (arr[i] > largest) {
            secondLargest = largest;
            largest = arr[i];
        } else if (arr[i] > secondLargest && arr[i] != largest) {
            secondLargest = arr[i];
        }

        if (arr[i] < smallest) {
            secondSmallest = smallest;
            smallest = arr[i];
        } else if (arr[i] < secondSmallest && arr[i] != smallest) {
            secondSmallest = arr[i];
        }
    }

    printf("\n--- Array Extremes ---\n");
    printf("Largest:          %d\n", largest);
    if (secondLargest == -2147483648) {
        printf("Second Largest:   Does not exist\n");
    } else {
        printf("Second Largest:   %d\n", secondLargest);
    }
    printf("Smallest:         %d\n", smallest);
    if (secondSmallest == 2147483647) {
        printf("Second Smallest:  Does not exist\n");
    } else {
        printf("Second Smallest:  %d\n", secondSmallest);
    }
}

void reverseArray(int arr[], int count) {
    int start = 0;
    int end = count - 1;
    while (start < end) {
        int temp = arr[start];
        arr[start] = arr[end];
        arr[end] = temp;
        start++;
        end--;
    }
    printf("\nArray reversed successfully.\n");
}

int removeDuplicates(int arr[], int count) {
    if (count < 2) {
        return count;
    }

    int uniqueCount = 1;
    for (int i = 1; i < count; i++) {
        int isDuplicate = 0;
        for (int j = 0; j < uniqueCount; j++) {
            if (arr[i] == arr[j]) {
                isDuplicate = 1;
                break;
            }
        }
        if (!isDuplicate) {
            arr[uniqueCount] = arr[i];
            uniqueCount++;
        }
    }
    return uniqueCount;
}

void countFrequencies(const int arr[], int count) {
    int visited[100] = {0};

    printf("\n--- Element Frequencies ---\n");
    for (int i = 0; i < count; i++) {
        if (visited[i] == 1) {
            continue;
        }

        int freq = 1;
        for (int j = i + 1; j < count; j++) {
            if (arr[i] == arr[j]) {
                freq++;
                visited[j] = 1;
            }
        }
        printf("Element %d : Appears %d time(s)\n", arr[i], freq);
    }
}

void sortArray(int arr[], int count) {
    int temp, swapped;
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
    int arr[100];
    int count = 0;
    int numToInsert;

    printf("=========================================\n");
    printf("        LEETCODE ARRAY CHALLENGE         \n");
    printf("=========================================\n");

    printf("How many elements do you want to insert? ");
    if (scanf("%d", &numToInsert) != 1 || numToInsert <= 0 || numToInsert > 100) {
        printf("Invalid entry size layout.\n");
        return 1;
    }
    while (getchar() != '\n');

    for (int i = 0; i < numToInsert; i++) {
        printf("Enter element %d value: ", i + 1);
        while (scanf("%d", &arr[count]) != 1) {
            printf("Invalid input. Enter an integer: ");
            while (getchar() != '\n');
        }
        while (getchar() != '\n');
        count++;
    }

    printf("\nInitial Array: ");
    displayArray(arr, count);

    findExtremes(arr, count);

    countFrequencies(arr, count);

    reverseArray(arr, count);
    printf("Reversed Array: ");
    displayArray(arr, count);

    count = removeDuplicates(arr, count);
    printf("\nArray After De-duplication: ");
    displayArray(arr, count);

    sortArray(arr, count);
    printf("\nFinal Sorted Unique Array: ");
    displayArray(arr, count);

    return 0;
}