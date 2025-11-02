#include <stdio.h>

#define MAX 100

void push(int stack[], int *top, int maxSize) {
    if (*top == maxSize - 1)
        printf(" Overflow\n");
    else {
        int element;
        printf("Enter the value to push: ");
        scanf("%d", &element);
        (*top)++;
        stack[*top] = element;
        printf(" %d pushed into stack successfully\n", element);
    }
}

void pop(int stack[], int *top) {
    if (*top == -1)
        printf(" Underflow\n");
    else {
        printf(" %d popped from stack.\n", stack[*top]);
        (*top)--;
    }
}

void peek(int stack[], int top) {
    if (top == -1)
        printf("Stack is empty.\n");
    else
        printf("Top element: %d\n", stack[top]);
}

void display(int stack[], int top) {
    if (top == -1)
        printf("Stack is empty.\n");
    else {
        printf("elements in stack:\n");
        for (int i = top; i >= 0; i--)
            printf("%d\n", stack[i]);
    }
}

int main() {
    int stack[MAX];
    int top = -1;
    int choice;
    int flag = 1;

    while (flag==1) {
        printf("\n--- Stack Menu ---\n");
        printf("1.PUSH\n");
        printf("2.POP\n");
        printf("3.PEEK\n");
        printf("4.DISPLAY\n");
        printf ("5. EXIT\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: 
              push(stack, &top, MAX); 
            break;
            case 2:
              pop(stack, &top); 
            break;
            case 3: 
              peek(stack, top); 
            break;
            case 4:
              display(stack, top); 
            break;
            case 5: 
               printf("Exiting program.\n"); 
               flag = 0;
            default: printf("Invalid option\n");
        }
    }
return 0;
}
