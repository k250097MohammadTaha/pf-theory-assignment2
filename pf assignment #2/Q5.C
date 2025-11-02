#include <stdio.h>
#include <string.h>

char toggle(char x) {
    x ^= (1 << 1);
    x ^= (1 << 4);
    return x;
}

void reverse(char str[]) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

void encodeMessage(char message[]) {
    reverse(message);
    for (int i = 0; message[i] != '\0'; i++) {
        message[i] = toggle(message[i]);
    }
    printf("Encoded Message: %s\n", message);
}

void decodeMessage(char message[]) {
    for (int i = 0; message[i] != '\0'; i++) {
        message[i] = toggle(message[i]);
    }
    reverse(message);
    printf("Decoded Message: %s\n", message);
}

int main() {
    int choice;
    char message[200];
    int flag = 1;
    while (flag == 1) {
        printf("\n----- TCS Encryption system -----\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                printf("Enter message to encode: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0';
                encodeMessage(message);
                break;
            case 2:
                printf("Enter message to decode: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0';
                decodeMessage(message);
                break;
            case 3:
                printf("Exiting the system.\n");
                flag = 0;
                break;
            default:
                printf("Wrong option! please re-enter.\n");
        }
    }
    return 0;
}
