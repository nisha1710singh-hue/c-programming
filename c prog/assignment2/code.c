#include <stdio.h>
#include <stdlib.h>

void getStringLength(const char str[]) {
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    printf("\nLength of the string: %d\n", length);
}

void reverseString(const char str[]) {
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    
    printf("\nReversed string: ");
    for (int i = length - 1; i >= 0; i--) {
        putchar(str[i]);
    }
    printf("\n");
}

void checkPalindrome(const char str[]) {
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    
    int isPalindrome = 1;
    int start = 0;
    int end = length - 1;
    
    while (start < end) {
        if (str[start] != str[end]) {
            isPalindrome = 0;
            break;
        }
        start++;
        end--;
    }
    
    if (isPalindrome) {
        printf("\nThe string is a palindrome.\n");
    } else {
        printf("\nThe string is not a palindrome.\n");
    }
}

void countCharacters(const char str[]) {
    int vowels = 0, digits = 0, spaces = 0;
    int i = 0;
    
    while (str[i] != '\0') {
        char ch = str[i];
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u' ||
            ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U') {
            vowels++;
        } else if (ch >= '0' && ch <= '9') {
            digits++;
        } else if (ch == ' ') {
            spaces++;
        }
        i++;
    }
    
    printf("\n--- Character Counts ---\n");
    printf("Vowels: %d\n", vowels);
    printf("Digits: %d\n", digits);
    printf("Spaces: %d\n", spaces);
}

void displayFrequency(const char str[]) {
    int freq[256] = {0};
    int i = 0;
    
    while (str[i] != '\0') {
        freq[(unsigned char)str[i]]++;
        i++;
    }
    
    printf("\n--- Character Frequencies ---\n");
    for (int j = 0; j < 256; j++) {
        if (freq[j] > 0) {
            printf("'%c' : %d\n", j, freq[j]);
        }
    }
}

int main() {
    char str[200];
    int choice;
    
    printf("=========================================\n");
    printf("         STRING UTILITY TOOLKIT          \n");
    printf("=========================================\n");
    
    printf("Enter a string: ");
    if (fgets(str, sizeof(str), stdin) == NULL) {
        return 1;
    }
    
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    if (length > 0 && str[length - 1] == '\n') {
        str[length - 1] = '\0';
    }
    
    do {
        printf("\n=========================================\n");
        printf(" MENU \n");
        printf("=========================================\n");
        printf("1. Find Length\n");
        printf("2. Reverse String\n");
        printf("3. Check Palindrome\n");
        printf("4. Count Vowels, Digits, and Spaces\n");
        printf("5. Display Character Frequency\n");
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
                getStringLength(str);
                break;
            case 2:
                reverseString(str);
                break;
            case 3:
                checkPalindrome(str);
                break;
            case 4:
                countCharacters(str);
                break;
            case 5:
                displayFrequency(str);
                break;
            case 6:
                printf("\nExiting the toolkit. Goodbye!\n");
                break;
            default:
                printf("\nInvalid option! Try again.\n");
        }
    } while (choice!= 6);
    
    return 0;
}