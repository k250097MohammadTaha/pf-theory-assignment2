#include<stdio.h>
#include<string.h>

#define maxBooks 100




void addNewBook(int isbns[], char titles[][50], float prices[], int quantities[], int *count) {
    if (*count >= maxBooks) {
        printf("Inventory is full\n");
        return;
    }

    int isbn;
    printf("Enter ISBN number: ");
    scanf("%d", &isbn);

    for (int i = 0; i < *count; i++) {
        if (isbns[i] == isbn) {
            printf("Same ISBN number already exists\n");
            return;
        }
    }

    isbns[*count] = isbn;
    getchar();
    printf("Enter Title: ");
    fgets(titles[*count], 50, stdin);
    titles[*count][strcspn(titles[*count], "\n")] = '\0';

    printf("Enter book Price: ");
    scanf("%f", &prices[*count]);
    printf("Enter book Quantity: ");
    scanf("%d", &quantities[*count]);

    (*count)++;
    printf("Book added successfully!\n");
}



void processSale(int isbns[], int quantities[], int count) {
    int isbn, copies, found = 0;
    printf("Enter ISBN for sale: ");
    scanf("%d", &isbn);

    for (int i = 0; i < count; i++) {
        if (isbns[i] == isbn) {
            found = 1;
            printf("Enter number of copies sold: ");
            scanf("%d", &copies);
            if (copies > quantities[i])
                printf("Error: Not enough stock available!\n");
            else {
                quantities[i] -= copies;
                printf("Sale processed successfully! Remaining stock: %d\n", quantities[i]);
            }
            break;
        }
    }

    if (!found)
        printf("Error: Book with ISBN %d not found.\n", isbn);
}   


    void lowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int count) {
    int found = 0;
    printf("\n------Low-Stock Report------\n");

    for (int i = 0; i < count; i++) {
        if (quantities[i] < 5) {
            printf("ISBN: %d | Title: %s | Price: %.2f | Quantity: %d\n",
                   isbns[i], titles[i], prices[i], quantities[i]);
            found = 1;
        }
    }

    if (!found)
        printf("No low-stock books\n");
}








int main(){
    int isbns[maxBooks];
    char titles[maxBooks][50];
    float prices[maxBooks];
    int quantities[maxBooks];
    int flag = 1;
    int choice;
    int count = 0;
    while(flag ==1){
    	
      printf("\n------ Liberty Books Inventory System ------\n");
      printf("1. Add a New Book\n");
      printf("2. Process a Sale\n");
      printf("3. Generate Low-Stock Report\n");
      printf("4. Exit system\n");
      printf("Enter your choice: ");
      scanf("%d", &choice);
      getchar();
	
     switch (choice) {
            case 1:
                addNewBook(isbns, titles, prices, quantities, &count);
                break;

            case 2:
                processSale(isbns, quantities, count);
                break;

            case 3:
                lowStockReport(isbns, titles, prices, quantities, count);
                break;

            case 4:
                printf("Exiting the system\n");
                flag = 0;
                break;

            default:
                printf("Invalid choice!re enter the choice\n");
        }
    }
    return 0;
}



            




