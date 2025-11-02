#include <stdio.h>
#include <string.h>

void customerInfo(char name[], char cnic[]);
void displayInventory(int quantity[], int price[]);
void addToCart(int quantity[], int price[], int *totalBill);
void showInvoice(char name[], char cnic[], int totalBill);

int main() {
    int quantity[4] = {50, 10, 20, 8};
    int price[4] = {100, 200, 300, 150};
    int totalBill = 0;
    char name[50], cnic[20];
    int choice;

    while (1) {
        printf("=====> Menu <=====\n");
        printf("1. Enter Customer Details\n2. Display Inventory\n3. Add to Cart\n4. Show Invoice\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                customerInfo(name, cnic);
                break;
            case 2:
                displayInventory(quantity, price);
                break;
            case 3:
                addToCart(quantity, price, &totalBill);
                break;
            case 4:
                showInvoice(name, cnic, totalBill);
                break;
            case 5:
                printf("Goodbye. Thanks for stopping by!\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}

void customerInfo(char name[], char cnic[]) {
    printf("Enter customer name: ");
    scanf("%s", name);
    printf("Enter CNIC number: ");
    scanf("%s", cnic);
}

void displayInventory(int quantity[], int price[]) {
    int i;
    printf("\nProduct Code\tQuantity\tPrice\n");
    for (i = 0; i < 4; i++) {
        printf("%d\t\t%d\t\t%d\n", i + 1, quantity[i], price[i]);
    }
}

void addToCart(int quantity[], int price[], int *totalBill) {
    int code, qty;
    printf("Enter product code (1-4): ");
    scanf("%d", &code);
    if(code > 4){
        printf("Invalid product code!");
        return;
    }
    printf("Enter quantity: ");
    scanf("%d", &qty);
    
        if (quantity[code - 1] >= qty) {
            quantity[code - 1] -= qty;
            *totalBill += qty * price[code - 1];
            printf("Item added successfully!\n");
        } else {
            printf("Not enough stock!\n");
        }
}

void showInvoice(char name[], char cnic[], int totalBill) {
    char promo[20];
    float discount = 0;
    printf("\nCustomer: %s\nCNIC: %s\n", name, cnic);
    printf("Total Bill: %d\n", totalBill);
    printf("Enter promo code (if any): ");
    scanf("%s", promo);

    if (strcmp(promo, "Eid2025") == 0) {
        discount = totalBill * 0.25;
        printf("Discount Applied: %.2f\n", discount);
        printf("Final Bill: %.2f\n", totalBill - discount);
    } else {
        printf("No discount applied.\nFinal Bill: %d\n", totalBill);
    }
}
