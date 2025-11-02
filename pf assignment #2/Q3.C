#include <stdio.h>
#define ROWS 3
#define COLS 3
#define POWER_ON (1<<0)
#define OVERLOAD (1<<1)
#define MAINTENANCE (1<<2)

void updateSector(int grid[ROWS][COLS], int row, int col, int flag, int set) {
    if (set)
        grid[row][col] |= flag;
    else
        grid[row][col] &= ~flag;
}

void querySector(int grid[ROWS][COLS], int row, int col) {
    int value = grid[row][col];
    printf("\nSector (%d,%d) Status:\n", row, col);
    printf(" Power: %s\n", (value & POWER_ON) ? "ON" : "OFF");
    printf(" Overload: %s\n", (value & OVERLOAD) ? "Yes" : "No");
    printf(" Maintenance Required: %s\n", (value & MAINTENANCE) ? "Yes" : "No");
}

void runDiagnostic(int grid[ROWS][COLS]) {
    int overloadCount = 0, maintenanceCount = 0;
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] & OVERLOAD) overloadCount++;
            if (grid[i][j] & MAINTENANCE) maintenanceCount++;
        }
    printf("\nSystem Diagnostic:\n");
    printf(" Total Overloaded Sectors: %d\n", overloadCount);
    printf(" Total Maintenance Required: %d\n", maintenanceCount);
}

int main() {
    int grid[ROWS][COLS] = {0};
    int choice, row, col, flag, set;
    while (1) {
        printf("\n--- IESCO Power Grid Menu ---\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter sector (row col): ");
                scanf("%d %d", &row, &col);
                printf("Select flag:\n1. Power\n2. Overload\n3. Maintenance\n");
                scanf("%d", &flag);
                flag = (flag == 1) ? POWER_ON : (flag == 2) ? OVERLOAD : MAINTENANCE;
                printf("Enter 1 to set or 0 to clear: ");
                scanf("%d", &set);
                updateSector(grid, row, col, flag, set);
                break;
            case 2:
                printf("Enter sector (row col): ");
                scanf("%d %d", &row, &col);
                querySector(grid, row, col);
                break;
            case 3:
                runDiagnostic(grid);
                break;
            case 4:
                printf("Exiting system.\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
}
