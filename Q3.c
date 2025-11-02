#include <stdio.h>

#define ROW 3
#define COL 3

void updateStatus(int grid[ROW][COL]);
void queryStatus(int grid[ROW][COL]);
void Diagnostics(int grid[ROW][COL]);

int main() {
    int grid[ROW][COL] = {0};
    int choice;

    while (1) {
        printf("=====> Power Grid Menu <=====\n");
        printf("1. Update Sector Status\n2. Query Sector Status\n3. Run System Diagnostics\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                updateStatus(grid);
                break;
            case 2:
                queryStatus(grid);
                break;
            case 3:
                Diagnostics(grid);
                break;
            case 4:
                printf("Exiting power grid. Taking off the safety gear..");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}

void updateStatus(int grid[ROW][COL]) {
    int r, c, bit, value;
    printf("Enter row and column: ");
    scanf("%d %d", &r, &c);
    printf("Enter bit to set/clear (0=Power,1=Overload,2=Maintenance): ");
    scanf("%d", &bit);
    printf("Enter value (1=set, 0=clear): ");
    scanf("%d", &value);

    if (value == 1)
        grid[r][c] |= (1 << bit);
    else
        grid[r][c] &= ~(1 << bit);

    printf("Sector (%d, %d) Updated successfully!\n", r, c);
}

void queryStatus(int grid[ROW][COL]) {
    int r, c;
    printf("Enter row and column: ");
    scanf("%d %d", &r, &c);

    int val = grid[r][c];
    printf("\nSector Status:\n");
    printf("Power: %s\n", (val & 1) ? "ON" : "OFF");
    printf("Overload: %s\n", (val & 2) ? "YES" : "NO");
    printf("Maintenance: %s\n", (val & 4) ? "REQUIRED" : "NO");
}

void Diagnostics(int grid[ROW][COL]) {
    int i, j, overload = 0, maintenance = 0;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            if (grid[i][j] & 2){
               overload++; 
            } 
            if (grid[i][j] & 4){
                maintenance++;
            } 
        }
    }
    printf("\nOverloaded Sectors: %d\n", overload);
    printf("\nMaintenance Required: %d\n", maintenance);
}
