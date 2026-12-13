/*
 * Program 5: Singly Linked List - deletion
 * Operations: Create list, Delete first, Delete a specified element,
 *             Delete last, Display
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

void deleteFirst(void)
{
    struct Node *temp;

    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    temp = head;
    head = head->next;
    printf("Deleted element: %d\n", temp->data);
    free(temp);
}

void deleteElement(int key)
{
    struct Node *temp = head, *prev = NULL;

    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Element %d not found\n", key);
        return;
    }
    if (prev == NULL)
        head = temp->next; /* deleting the first node */
    else
        prev->next = temp->next;
    printf("Deleted element: %d\n", temp->data);
    free(temp);
}

void deleteLast(void)
{
    struct Node *temp = head, *prev = NULL;

    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    while (temp->next != NULL) {
        prev = temp;
        temp = temp->next;
    }
    if (prev == NULL)
        head = NULL; /* only one node */
    else
        prev->next = NULL;
    printf("Deleted element: %d\n", temp->data);
    free(temp);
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
    int choice, key;

    while (1) {
        printf("\n--- SINGLY LINKED LIST (DELETION) ---\n");
        printf("1. Create list\n2. Delete first\n3. Delete specified element\n");
        printf("4. Delete last\n5. Display\n6. Exit\n");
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
            deleteFirst();
            break;
        case 3:
            printf("Enter element to delete: ");
            if (readInt(&key))
                deleteElement(key);
            else
                printf("Invalid input\n");
            break;
        case 4:
            deleteLast();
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
