#include <stdio.h>
#include <string.h>


#define TOGGLE_MASK 18


void displayMenu();
void reverse(char str[]);
void toggleMessageBits(char message[]);
void encode(char message[]);
void decode(char message[]);

int main() {
    int choice;
    char message[256];

    do {
        displayMenu();
        printf("Enter your choice (1-3): ");
        scanf("%d", &choice);
        

        
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                printf("\nEnter the message you want to ENCODE: ");
                fgets(message, sizeof(message), stdin);
                
                message[strcspn(message, "\n")] = 0;
                
                encode(message);
                printf("\n--- Encoded Message ---\n%s\n", message);
                break;

            case 2:
                printf("\nEnter the message to DECODE: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = 0;

                decode(message);
                printf("\n--- Decoded Message ---\n%s\n", message);
                break;

            case 3:
                printf("\nExiting...Goodbye!\n");
                break;

            default:
                printf("\nInvalid choice. Please enter a number between 1 and 3.\n");
                break;
        }

        if (choice != 3) {
            printf("\nPress Enter to continue...");
            getchar(); 
        }

    } while (choice != 3);

    return 0;
}


void displayMenu() {
    printf("==========================================\n");
    printf("  TCS Secure Messaging Command-Line Tool\n");
    printf("==========================================\n");
    printf("1. Encode Message\n");
    printf("2. Decode Message\n");
    printf("3. Exit\n");
}


void reverse(char str[]) {
    int start = 0;
    int end = strlen(str) - 1;
    char temp;

    while (start < end) {
        
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;

        
        start++;
        end--;
    }
}


void toggleMessageBits(char message[]) {
    for (int i = 0; message[i] != '\0'; i++) {
        message[i] = message[i] ^ TOGGLE_MASK;
    }
}


void encode(char message[]) {
    
    reverse(message);
    
    
    toggleMessageBits(message);
}


void decode(char message[]) {
    
    toggleMessageBits(message);
    
    
    reverse(message);
}