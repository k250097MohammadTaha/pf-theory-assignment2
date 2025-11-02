#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 4
#define MAX_CART 10

struct Product {
    char productCode[5];
    int stockQty;
    float unitPrice;
};

struct CartItem {
    char itemCode[5];
    int itemQty;
    float itemTotal;
};

void getCustomerInfo(char customerName[], char customerID[]) {
    printf("Enter Customer Name: ");
    fgets(customerName, 50, stdin);
    customerName[strcspn(customerName, "\n")] = '\0';
    printf("Enter Customer CNIC: ");
    fgets(customerID, 20, stdin);
    customerID[strcspn(customerID, "\n")] = '\0';
}

void showInventory(struct Product inventory[]) {
    printf("\nProduct Code | Quantity | Price\n");
    for (int x = 0; x < MAX_PRODUCTS; x++) {
        printf("%10s | %8d | %.2f\n", inventory[x].productCode, inventory[x].stockQty, inventory[x].unitPrice);
    }
}

int searchProduct(struct Product inventory[], char code[]) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].productCode, code) == 0)
            return i;
    }
    return -1;
}

void modifyInventory(struct Product inventory[], int pos, int purchaseQty) {
    if (pos != -1 && inventory[pos].stockQty >= purchaseQty)
        inventory[pos].stockQty -= purchaseQty;
    else
        printf("Invalid product or insufficient stock.\n");
}

void addCartItem(struct Product inventory[], struct CartItem basket[], int *cartSize) {
    char code[5];
    int qty;
    printf("Enter Product Code: ");
    scanf("%s", code);
    int idx = searchProduct(inventory, code);
    if (idx == -1) {
        printf("Product not found.\n");
        return;
    }
    printf("Enter Quantity: ");
    scanf("%d", &qty);
    if (qty > inventory[idx].stockQty) {
        printf("Not enough stock available.\n");
        return;
    }
    strcpy(basket[*cartSize].itemCode, code);
    basket[*cartSize].itemQty = qty;
    basket[*cartSize].itemTotal = qty * inventory[idx].unitPrice;
    (*cartSize)++;
    modifyInventory(inventory, idx, qty);
    printf("Item added to cart successfully.\n");
}

float getTotalBill(struct CartItem basket[], int cartSize) {
    float sumTotal = 0;
    for (int k = 0; k < cartSize; k++) {
        sumTotal += basket[k].itemTotal;
    }
    return sumTotal;
}

void printInvoice(char customerName[], char customerID[], struct CartItem basket[], int cartSize, float grandTotal, float offer) {
    printf("\n--- INVOICE ---\n");
    printf("Customer: %s\nCNIC: %s\n", customerName, customerID);
    printf("Items Purchased:\n");
    for (int z = 0; z < cartSize; z++) {
        printf("Code: %s | Qty: %d | Total: %.2f\n",
               basket[z].itemCode, basket[z].itemQty, basket[z].itemTotal);
    }
    printf("\n Bill without discount: %.2f\n", grandTotal);
    if (offer > 0)
        printf(" Bill with 25%% discount: %.2f\n", grandTotal * (1 - offer));
}

int main() {
    struct Product inventory[MAX_PRODUCTS] = {
        {"001", 50, 100},
        {"002", 10, 200},
        {"003", 20, 300},
        {"004", 8, 150}
    };

    struct CartItem basket[MAX_CART];
    int cartSize = 0;
    char customerName[50], customerID[20];
    int option;
    float grandTotal = 0;
    int active = 1;

    while (active == 1) {
        printf("\n--- Supermarket System ---\n");
        printf("1. Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Total Bill\n");
        printf("5. Show Invoice\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &option);
        getchar(); 

        switch (option) {
            case 1:
                getCustomerInfo(customerName, customerID);
                break;
            case 2:
                showInventory(inventory);
                break;
            case 3:
                addCartItem(inventory, basket, &cartSize);
                break;
            case 4: {
                grandTotal = getTotalBill(basket, cartSize);
                printf("Total Bill: %.2f\n", grandTotal);
                char discountCode[10];
                printf("Enter promo code (or 'none'): ");
                scanf("%s", discountCode);
                if (strcmp(discountCode, "Eid2025") == 0)
                    printf("Discount Applied! New Total: %.2f\n", grandTotal * 0.75);
                else
                    printf("Discount not applied.\n");
                break;
            }
            case 5:
                grandTotal = getTotalBill(basket, cartSize);
                printInvoice(customerName, customerID, basket, cartSize, grandTotal, 0.25);
                break;
            case 6:
                printf("Exiting system.\n");
                active = 0;
                break;
            default:
                printf("Invalid option\n");
        }
    }
    return 0;
}
