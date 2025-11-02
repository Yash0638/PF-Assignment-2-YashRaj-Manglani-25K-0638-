#include <stdio.h>

#define MAX 5

void push(int stack[], int *top);
void pop(int stack[], int *top);
void peek(int stack[], int top);
void display(int stack[], int top);

int main() {
    int stack[MAX], top = -1, choice;

    while (1) {
        printf("\n===== Stack Menu =====\n");
        printf("1. PUSH\n2. POP\n3. PEEK\n4. DISPLAY\n5. EXIT\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                push(stack, &top);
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
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}

void push(int stack[], int *top) {
    int value;
    if (*top == MAX - 1) {
        printf("Stack Overflow!\n");
        return;
    }
    printf("Enter value: ");
    scanf("%d", &value);
    stack[++(*top)] = value;
    printf("%d pushed.\n", value);
}

void pop(int stack[], int *top) {
    if (*top == -1) {
        printf("Stack Underflow!\n");
        return;
    }
    printf("%d popped.\n", stack[(*top)--]);
}

void peek(int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty!\n");
        return;
    }
    printf("Top element: %d\n", stack[top]);
}

void display(int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty!\n");
        return;
    }
    printf("Stack elements:\n");
    for (int i = top; i >= 0; i--)
        printf("%d\n", stack[i]);
}
