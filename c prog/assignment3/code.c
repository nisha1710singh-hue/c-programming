#include <stdio.h>

void displayAddressesAndDereference() {
    int number = 42;
    int *ptr = &number;
    
    printf("\n--- Memory Addresses and Dereferencing ---\n");
    printf("Value of number: %d\n", number);
    printf("Address of number (&number): %p\n", (void*)&number);
    printf("Value stored in pointer (ptr): %p\n", (void*)ptr);
    printf("Address of pointer (&ptr): %p\n", (void*)&ptr);
    printf("Dereferenced value (*ptr): %d\n", *ptr);
}

void swapNumbers(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void traverseArrayWithPointers() {
    int arr[5] = {10, 20, 30, 40, 50};
    int *ptr = arr;
    
    printf("\n--- Traversing Array Using Pointers ---\n");
    for (int i = 0; i < 5; i++) {
        printf("Element %d: Value = %d, Address = %p\n", i, *(ptr + i), (void*)(ptr + i));
    }
}

void demonstratePointerArithmetic() {
    int arr[3] = {100, 200, 300};
    int *ptr = arr;
    
    printf("\n--- Pointer Arithmetic ---\n");
    printf("Initial pointer points to: %d (Address: %p)\n", *ptr, (void*)ptr);
    
    ptr++;
    printf("After ptr++, points to: %d (Address: %p)\n", *ptr, (void*)ptr);
    
    ptr += 1;
    printf("After ptr += 1, points to: %d (Address: %p)\n", *ptr, (void*)ptr);
    
    ptr -= 2;
    printf("After ptr -= 2, back to: %d (Address: %p)\n", *ptr, (void*)ptr);
}

int main() {
    int choice;
    int num1 = 15, num2 = 85;
    
    do {
        printf("\n=========================================\n");
        printf("           POINTER PLAYGROUND            \n");
        printf("=========================================\n");
        printf("1. Display Addresses & Dereference\n");
        printf("2. Swap Two Numbers Using Pointers\n");
        printf("3. Traverse an Array Using Pointers\n");
        printf("4. Demonstrate Pointer Arithmetic\n");
        printf("5. Exit\n");
        printf("=========================================\n");
        printf("Enter your choice (1-5): ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a valid number.\n");
            while (getchar() != '\n');
            continue;
        }
        
        switch (choice) {
            case 1:
                displayAddressesAndDereference();
                break;
            case 2:
                printf("\nBefore swap: num1 = %d, num2 = %d\n", num1, num2);
                swapNumbers(&num1, &num2);
                printf("After swap:  num1 = %d, num2 = %d\n", num1, num2);
                break;
            case 3:
                traverseArrayWithPointers();
                break;
            case 4:
                demonstratePointerArithmetic();
                break;
            case 5:
                printf("\nExiting Pointer Playground. Goodbye!\n");
                break;
            default:
                printf("\nInvalid option! Try again.\n");
        }
    } while (choice != 5);
    
    return 0;
}