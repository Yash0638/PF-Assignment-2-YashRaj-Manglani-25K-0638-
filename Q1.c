#include <stdio.h>
#include <string.h>

#define maxBooks 100
#define titleLen 50


void addBook(int isbns[], char titles[][titleLen], float prices[], int quantities[], int *bookCount);
void processSale(int isbns[], int quantities[], int bookCount);
void LowStockReport(int isbns[], char titles[][titleLen], float prices[], int quantities[], int bookCount);


int main() {
    int isbns[maxBooks];
    char titles[maxBooks][titleLen];
    float prices[maxBooks];
    int quantities[maxBooks];
    int bookCount = 0;
    int choice;

    do {
        printf("\n=====> Yash's Liberty Books Inventory System <=====\n");
        printf("1. Add a New Book\n2. Process a Sale\n3. Generate Report for Low-Stock\n4. Exit ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                addBook(isbns, titles, prices, quantities, &bookCount);
                break;
            case 2:
                processSale(isbns, quantities, bookCount);
                break;
            case 3:
                LowStockReport(isbns, titles, prices, quantities, bookCount);
                break;
            case 4:
                printf("Goodbye!. Please visit again\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}


void processSale(int isbns[], int quantities[], int bookCount) {
    if (bookCount == 0) {
        printf("No books available in inventory!\n");
        return;
    }

    int isbn, amtSold, i, found = 0;
    printf("Enter ISBN of book sold: ");
    scanf("%d", &isbn);

    for (i = 0; i < bookCount; i++) {
        if (isbns[i] == isbn) {
            found = 1;
            printf("Enter number of copies sold: ");
            scanf("%d", &amtSold);

            if (quantities[i] >= amtSold) {
                quantities[i] -= amtSold;
                printf("Sale processed successfully! Remaining stock: %d\n", quantities[i]);
            } 
            else {
                printf("Error: Not enough stock available. Current quantity: %d\n", quantities[i]);
            }
            break;
        }
    }

    if (!found)
        printf("Book with ISBN %d not found!\n", isbn);
}

void addBook(int isbns[], char titles[][titleLen], float prices[], int quantities[], int *bookCount) {
    if (*bookCount >= maxBooks) {
        printf("Error: Inventory full! Cannot add more books.\n");
        return;
    }

    int isbn, i;
    char title[titleLen];
    float price;
    int quantity;

    printf("Enter ISBN: ");
    scanf("%d", &isbn);
    getchar();

    
    for (i = 0; i < *bookCount; i++) {
        if (isbns[i] == isbn) {
            printf("Error: Book with ISBN %d already exists!\n", isbn);
            return;
        }
    }

    printf("Enter Title: ");
    fgets(title, titleLen, stdin);
    title[strcspn(title, "\n")] = '\0'; 

    printf("Enter Price: ");
    scanf("%f", &price);

    printf("Enter Quantity: ");
    scanf("%d", &quantity);

    
    isbns[*bookCount] = isbn;
    strcpy(titles[*bookCount], title);
    prices[*bookCount] = price;
    quantities[*bookCount] = quantity;

    (*bookCount)++;

    printf("Book added successfully!\n");
}

void LowStockReport(int isbns[], char titles[][titleLen], float prices[], int quantities[], int bookCount) {
    int i, found = 0;

    printf("\n----- Low-Stock Report (Quantity < 5) -----\n");
    for (i = 0; i < bookCount; i++) {
        if (quantities[i] < 5) {
            printf("ISBN: %d | Title: %s | Quantity: %d | Price: %.2f\n",
                   isbns[i], titles[i],quantities[i], prices[i]);
            found = 1;
        }
    }

    if (!found)
        printf("No books are low on stock.\n");
}
