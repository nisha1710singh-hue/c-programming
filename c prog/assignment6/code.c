#include <stdio.h>
#include <stdlib.h>

#define MAX_PRODUCTS 100

struct Product {
    int id;
    char name[50];
    float price;
    int quantity;
};

void addProduct(struct Product arr[], int *count) {
    if (*count >= MAX_PRODUCTS) {
        printf("\nInventory capacity reached.\n");
        return;
    }

    printf("\nEnter Product ID: ");
    if (scanf("%d", &arr[*count].id) != 1) {
        printf("Invalid ID.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    printf("Enter Product Name: ");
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

    printf("Enter Product Price: ");
    if (scanf("%f", &arr[*count].price) != 1 || arr[*count].price < 0) {
        printf("Invalid Price.\n");
        while (getchar() != '\n');
        return;
    }

    printf("Enter Product Quantity: ");
    if (scanf("%d", &arr[*count].quantity) != 1 || arr[*count].quantity < 0) {
        printf("Invalid Quantity.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    (*count)++;
    printf("\nProduct added successfully.\n");
}

void displayInventory(const struct Product arr[], int count) {
    if (count == 0) {
        printf("\nInventory is empty.\n");
        return;
    }

    printf("\n--- Current Inventory Status ---\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d | Name: %s | Price: $%.2f | Qty: %d\n", 
               arr[i].id, arr[i].name, arr[i].price, arr[i].quantity);
    }
}

int findProductIndex(const struct Product arr[], int count, int searchId) {
    for (int i = 0; i < count; i++) {
        if (arr[i].id == searchId) {
            return i;
        }
    }
    return -1;
}

void searchProduct(const struct Product arr[], int count) {
    if (count == 0) {
        printf("\nInventory is empty.\n");
        return;
    }

    int searchId;
    printf("\nEnter Product ID to search: ");
    if (scanf("%d", &searchId) != 1) {
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    int index = findProductIndex(arr, count, searchId);
    if (index != -1) {
        printf("\nProduct Found:\nID: %d | Name: %s | Price: $%.2f | Qty: %d\n", 
               arr[index].id, arr[index].name, arr[index].price, arr[index].quantity);
    } else {
        printf("\nProduct with ID %d not found.\n", searchId);
    }
}

void updateProduct(struct Product arr[], int count) {
    if (count == 0) {
        printf("\nInventory is empty.\n");
        return;
    }

    int searchId;
    printf("\nEnter Product ID to update: ");
    if (scanf("%d", &searchId) != 1) {
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    int index = findProductIndex(arr, count, searchId);
    if (index == -1) {
        printf("\nProduct with ID %d not found.\n", searchId);
        return;
    }

    printf("\nEnter New Price: ");
    if (scanf("%f", &arr[index].price) != 1 || arr[index].price < 0) {
        printf("Invalid Price.\n");
        while (getchar() != '\n');
        return;
    }

    printf("Enter New Quantity: ");
    if (scanf("%d", &arr[index].quantity) != 1 || arr[index].quantity < 0) {
        printf("Invalid Quantity.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    printf("\nProduct details updated successfully.\n");
}

void sortProductsByPrice(struct Product arr[], int count) {
    if (count < 2) {
        return;
    }

    struct Product temp;
    int swapped;

    for (int i = 0; i < count - 1; i++) {
        swapped = 0;
        for (int j = 0; j < count - i - 1; j++) {
            if (arr[j].price > arr[j + 1].price) {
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
    printf("\nInventory sorted by price in ascending order.\n");
    displayInventory(arr, count);
}

void calculateTotalValue(const struct Product arr[], int count) {
    float totalValue = 0.0;
    for (int i = 0; i < count; i++) {
        totalValue += (arr[i].price * arr[i].quantity);
    }
    printf("\nTotal Inventory Value: $%.2f\n", totalValue);
}

int main() {
    struct Product inventory[MAX_PRODUCTS];
    int count = 0;
    int choice;

    do {
        printf("\n=========================================\n");
        printf("       INVENTORY MANAGEMENT SYSTEM       \n");
        printf("=========================================\n");
        printf("1. Add Product\n");
        printf("2. Display All Products\n");
        printf("3. Search Product by ID\n");
        printf("4. Update Product Price & Quantity\n");
        printf("5. Sort Products by Price\n");
        printf("6. Calculate Total Inventory Value\n");
        printf("7. Exit\n");
        printf("=========================================\n");
        printf("Enter your choice (1-7): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a valid number.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                addProduct(inventory, &count);
                break;
            case 2:
                displayInventory(inventory, count);
                break;
            case 3:
                searchProduct(inventory, count);
                break;
            case 4:
                updateProduct(inventory, count);
                break;
            case 5:
                sortProductsByPrice(inventory, count);
                break;
            case 6:
                calculateTotalValue(inventory, count);
                break;
            case 7:
                printf("\nExiting Inventory System. Goodbye!\n");
                break;
            default:
                printf("\nInvalid option! Try again.\n");
        }
    } while (choice != 7);

    return 0;
}