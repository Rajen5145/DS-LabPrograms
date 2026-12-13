/*
 * Program 4: Singly Linked List - creation and insertion
 * Operations: Create list, Insert at beginning, Insert at position,
 *             Insert at end, Display
 */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *head = NULL;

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

struct Node *newNode(int data)
{
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    if (node == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    node->data = data;
    node->next = NULL;
    return node;
}

void insertBeginning(int data)
{
    struct Node *node = newNode(data);
    node->next = head;
    head = node;
}

void insertEnd(int data)
{
    struct Node *node = newNode(data);
    struct Node *temp;

    if (head == NULL) {
        head = node;
        return;
    }
    for (temp = head; temp->next != NULL; temp = temp->next)
        ;
    temp->next = node;
}

/* Positions start at 1. Position (length + 1) inserts at the end. */
void insertAtPosition(int data, int pos)
{
    struct Node *temp = head;
    struct Node *node;
    int i;

    if (pos < 1) {
        printf("Invalid position\n");
        return;
    }
    if (pos == 1) {
        insertBeginning(data);
        return;
    }
    for (i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;
    if (temp == NULL) {
        printf("Invalid position\n");
        return;
    }
    node = newNode(data);
    node->next = temp->next;
    temp->next = node;
}

void createList(void)
{
    int n, i, data;

    printf("Enter number of nodes: ");
    if (!readInt(&n) || n < 0) {
        printf("Invalid input\n");
        return;
    }
    for (i = 1; i <= n; i++) {
        printf("Enter data for node %d: ", i);
        if (!readInt(&data)) {
            printf("Invalid input\n");
            return;
        }
        insertEnd(data);
    }
    printf("List created\n");
}

void display(void)
{
    struct Node *temp;

    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    printf("Linked List: ");
    for (temp = head; temp != NULL; temp = temp->next)
        printf("%d -> ", temp->data);
    printf("NULL\n");
}

int main(void)
{
    int choice, data, pos;

    while (1) {
        printf("\n--- SINGLY LINKED LIST (INSERTION) ---\n");
        printf("1. Create list\n2. Insert at beginning\n3. Insert at position\n");
        printf("4. Insert at end\n5. Display\n6. Exit\n");
        printf("Enter your choice: ");
        if (!readInt(&choice)) {
            printf("Invalid input\n");
            continue;
        }

        switch (choice) {
        case 1:
            createList();
            break;
        case 2:
            printf("Enter data: ");
            if (readInt(&data))
                insertBeginning(data);
            else
                printf("Invalid input\n");
            break;
        case 3:
            printf("Enter data and position: ");
            if (readInt(&data) && readInt(&pos))
                insertAtPosition(data, pos);
            else
                printf("Invalid input\n");
            break;
        case 4:
            printf("Enter data: ");
            if (readInt(&data))
                insertEnd(data);
            else
                printf("Invalid input\n");
            break;
        case 5:
            display();
            break;
        case 6:
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
