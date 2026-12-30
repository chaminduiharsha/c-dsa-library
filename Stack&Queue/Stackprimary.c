
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node structure
struct node {
    int data;
    struct node *next;
};

// Stack structure
struct Stack {
    struct node *top;
};

// Initialize Stack
void initializeStack(struct Stack *stack) {
    stack->top = NULL;
}

// Create Node
struct node *createnode(int value) {

    struct node *newnode =
        (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    newnode->data = value;
    newnode->next = NULL;

    return newnode;
}

// Check Stack Empty
int IsEmpty(struct Stack *stack) {
    return stack->top == NULL;
}

// Peek
int peek(struct Stack *stack) {

    if (IsEmpty(stack)) {
        printf("Stack is empty!\n");
        return -1;
    }

    return stack->top->data;
}

// Push
void push(struct Stack *stack, int value) {

    struct node *newnode = createnode(value);

    if (newnode == NULL) {
        return;
    }

    newnode->next = stack->top;
    stack->top = newnode;

    printf("%d pushed into stack\n", value);
}

// Pop
void pop(struct Stack *stack) {

    if (IsEmpty(stack)) {
        printf("Stack underflow!\n");
        return;
    }

    struct node *temp = stack->top;

    printf("Popped value: %d\n", temp->data);

    stack->top = stack->top->next;

    free(temp);
}

// Display
void display(struct Stack *stack) {

    if (IsEmpty(stack)) {
        printf("Empty stack!\n");
        return;
    }

    struct node *temp = stack->top;

    printf("\nStack elements:\n");

    while (temp != NULL) {
        printf("%d\n", temp->data);
        temp = temp->next;
    }
}

// Free Stack Memory
void freeStack(struct Stack *stack) {

    while (!IsEmpty(stack)) {
        pop(stack);
    }
}

// Main Function
int main() {

    struct Stack stack;

    initializeStack(&stack);

    int choice, value;

    while (1) {

        printf("\n===== STACK MENU =====\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Check Empty\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Enter value: ");
                scanf("%d", &value);

                push(&stack, value);
                break;

            case 2:
                pop(&stack);
                break;

            case 3:
                if (!IsEmpty(&stack)) {
                    printf("Top element: %d\n",
                           peek(&stack));
                } else {
                    printf("Stack is empty!\n");
                }
                break;

            case 4:
                display(&stack);
                break;

            case 5:
                if (IsEmpty(&stack)) {
                    printf("Stack is empty!\n");
                } else {
                    printf("Stack is not empty!\n");
                }
                break;

            case 6:
                freeStack(&stack);
                printf("Program terminated.\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

