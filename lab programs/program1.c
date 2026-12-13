/*
 * Program 1: Stack using an array
 * Operations: Push, Pop, Peek, Display
 * Handles stack overflow and underflow.
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX 5

int stack[MAX];
int top = -1;

/* Reads an integer; returns 1 on success, 0 on invalid input. Exits on end of input. */
int readInt(int *x)
{
    int c;
    if (scanf("%d", x) == 1)
        return 1;
    if (feof(stdin))
        exit(0);
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    return 0;
}

void push(int item)
{
    if (top == MAX - 1) {
        printf("Stack Overflow! Cannot push %d\n", item);
        return;
    }
    stack[++top] = item;
    printf("%d pushed onto the stack\n", item);
}

void pop(void)
{
    if (top == -1) {
        printf("Stack Underflow! Stack is empty\n");
        return;
    }
    printf("Popped element: %d\n", stack[top--]);
}

void peek(void)
{
    if (top == -1)
        printf("Stack is empty\n");
    else
        printf("Top element: %d\n", stack[top]);
}

void display(void)
{
    int i;
    if (top == -1) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack elements (top to bottom):\n");
    for (i = top; i >= 0; i--)
        printf("| %d |\n", stack[i]);
}

int main(void)
{
    int choice, item;

    while (1) {
        printf("\n--- STACK MENU ---\n");
        printf("1. Push\n2. Pop\n3. Peek\n4. Display\n5. Exit\n");
        printf("Enter your choice: ");
        if (!readInt(&choice)) {
            printf("Invalid input\n");
            continue;
        }

        switch (choice) {
        case 1:
            printf("Enter element to push: ");
            if (readInt(&item))
                push(item);
            else
                printf("Invalid input\n");
            break;
        case 2:
            pop();
            break;
        case 3:
            peek();
            break;
        case 4:
            display();
            break;
        case 5:
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
