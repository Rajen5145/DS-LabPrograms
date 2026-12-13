/*
 * Program 7: Doubly Linked List
 * Operations: Create list, Insert a new node to the left of a given node,
 *             Delete a node by value, Display
 */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev;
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
    node->prev = node->next = NULL;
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
    node->prev = temp;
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

struct Node *search(int key)
{
    struct Node *temp = head;
    while (temp != NULL && temp->data != key)
        temp = temp->next;
    return temp;
}

void insertLeft(int key, int data)
{
    struct Node *target = search(key);
    struct Node *node;

    if (target == NULL) {
        printf("Node with value %d not found\n", key);
        return;
    }
    node = newNode(data);
    node->next = target;
    node->prev = target->prev;
    if (target->prev != NULL)
        target->prev->next = node;
    else
        head = node; /* inserting before the first node */
    target->prev = node;
    printf("%d inserted to the left of %d\n", data, key);
}

void deleteValue(int key)
{
    struct Node *target = search(key);

    if (target == NULL) {
        printf("Node with value %d not found\n", key);
        return;
    }
    if (target->prev != NULL)
        target->prev->next = target->next;
    else
        head = target->next;
    if (target->next != NULL)
        target->next->prev = target->prev;
    printf("Deleted element: %d\n", target->data);
    free(target);
}

void display(void)
{
    struct Node *temp;

    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    printf("Doubly Linked List: NULL <-> ");
    for (temp = head; temp != NULL; temp = temp->next)
        printf("%d <-> ", temp->data);
    printf("NULL\n");
}

int main(void)
{
    int choice, key, data;

    while (1) {
        printf("\n--- DOUBLY LINKED LIST ---\n");
        printf("1. Create list\n2. Insert to the left of a node\n");
        printf("3. Delete node by value\n4. Display\n5. Exit\n");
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
            printf("Enter value of the existing node: ");
            if (!readInt(&key)) {
                printf("Invalid input\n");
                break;
            }
            printf("Enter data for the new node: ");
            if (!readInt(&data)) {
                printf("Invalid input\n");
                break;
            }
            insertLeft(key, data);
            break;
        case 3:
            printf("Enter value to delete: ");
            if (readInt(&key))
                deleteValue(key);
            else
                printf("Invalid input\n");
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
