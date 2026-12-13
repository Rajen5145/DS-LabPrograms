/*
 * Program 6: Singly Linked List operations
 *   a) Sort, Reverse and Concatenate two linked lists
 *   b) Stack using a singly linked list
 *   c) Queue using a singly linked list
 */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *list1 = NULL, *list2 = NULL;
struct Node *top = NULL;                   /* stack */
struct Node *front = NULL, *rear = NULL;   /* queue */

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

void display(struct Node *head)
{
    if (head == NULL) {
        printf("Empty\n");
        return;
    }
    for (; head != NULL; head = head->next)
        printf("%d -> ", head->data);
    printf("NULL\n");
}

void freeList(struct Node *head)
{
    struct Node *next;
    for (; head != NULL; head = next) {
        next = head->next;
        free(head);
    }
}

/* Builds a new list from user input and returns its head. */
struct Node *createList(void)
{
    struct Node *head = NULL, *tail = NULL, *node;
    int n, i, data;

    printf("Enter number of nodes: ");
    if (!readInt(&n) || n < 0) {
        printf("Invalid input\n");
        return NULL;
    }
    for (i = 1; i <= n; i++) {
        printf("Enter data for node %d: ", i);
        if (!readInt(&data)) {
            printf("Invalid input\n");
            break;
        }
        node = newNode(data);
        if (head == NULL)
            head = node;
        else
            tail->next = node;
        tail = node;
    }
    return head;
}

/* ---------- a) Sort, Reverse, Concatenate ---------- */

void sortList(struct Node *head)
{
    struct Node *i, *j;
    int temp;

    for (i = head; i != NULL; i = i->next)
        for (j = i->next; j != NULL; j = j->next)
            if (i->data > j->data) {
                temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
}

struct Node *reverseList(struct Node *head)
{
    struct Node *prev = NULL, *next;

    while (head != NULL) {
        next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}

struct Node *concatenate(struct Node *a, struct Node *b)
{
    struct Node *temp;

    if (a == NULL)
        return b;
    for (temp = a; temp->next != NULL; temp = temp->next)
        ;
    temp->next = b;
    return a;
}

void listMenu(void)
{
    int choice;

    while (1) {
        printf("\n--- LINKED LIST OPERATIONS ---\n");
        printf("1. Create List 1\n2. Create List 2\n3. Sort List 1\n4. Reverse List 1\n");
        printf("5. Concatenate List 2 onto List 1\n6. Display both lists\n7. Back\n");
        printf("Enter your choice: ");
        if (!readInt(&choice)) {
            printf("Invalid input\n");
            continue;
        }

        switch (choice) {
        case 1:
            freeList(list1);
            list1 = createList();
            break;
        case 2:
            freeList(list2);
            list2 = createList();
            break;
        case 3:
            sortList(list1);
            printf("Sorted List 1: ");
            display(list1);
            break;
        case 4:
            list1 = reverseList(list1);
            printf("Reversed List 1: ");
            display(list1);
            break;
        case 5:
            list1 = concatenate(list1, list2);
            list2 = NULL; /* List 2's nodes now belong to List 1 */
            printf("Concatenated List: ");
            display(list1);
            break;
        case 6:
            printf("List 1: ");
            display(list1);
            printf("List 2: ");
            display(list2);
            break;
        case 7:
            return;
        default:
            printf("Invalid choice\n");
        }
    }
}

/* ---------- b) Stack using SLL ---------- */

void push(int data)
{
    struct Node *node = newNode(data);
    node->next = top;
    top = node;
    printf("%d pushed\n", data);
}

void pop(void)
{
    struct Node *temp;

    if (top == NULL) {
        printf("Stack Underflow!\n");
        return;
    }
    temp = top;
    top = top->next;
    printf("Popped element: %d\n", temp->data);
    free(temp);
}

void stackMenu(void)
{
    int choice, data;

    while (1) {
        printf("\n--- STACK USING SLL ---\n");
        printf("1. Push\n2. Pop\n3. Display\n4. Back\n");
        printf("Enter your choice: ");
        if (!readInt(&choice)) {
            printf("Invalid input\n");
            continue;
        }

        switch (choice) {
        case 1:
            printf("Enter element to push: ");
            if (readInt(&data))
                push(data);
            else
                printf("Invalid input\n");
            break;
        case 2:
            pop();
            break;
        case 3:
            printf("Stack (top first): ");
            display(top);
            break;
        case 4:
            return;
        default:
            printf("Invalid choice\n");
        }
    }
}

/* ---------- c) Queue using SLL ---------- */

void enqueue(int data)
{
    struct Node *node = newNode(data);

    if (rear == NULL)
        front = rear = node;
    else {
        rear->next = node;
        rear = node;
    }
    printf("%d enqueued\n", data);
}

void dequeue(void)
{
    struct Node *temp;

    if (front == NULL) {
        printf("Queue Underflow!\n");
        return;
    }
    temp = front;
    front = front->next;
    if (front == NULL)
        rear = NULL;
    printf("Dequeued element: %d\n", temp->data);
    free(temp);
}

void queueMenu(void)
{
    int choice, data;

    while (1) {
        printf("\n--- QUEUE USING SLL ---\n");
        printf("1. Enqueue\n2. Dequeue\n3. Display\n4. Back\n");
        printf("Enter your choice: ");
        if (!readInt(&choice)) {
            printf("Invalid input\n");
            continue;
        }

        switch (choice) {
        case 1:
            printf("Enter element to enqueue: ");
            if (readInt(&data))
                enqueue(data);
            else
                printf("Invalid input\n");
            break;
        case 2:
            dequeue();
            break;
        case 3:
            printf("Queue (front first): ");
            display(front);
            break;
        case 4:
            return;
        default:
            printf("Invalid choice\n");
        }
    }
}

int main(void)
{
    int choice;

    while (1) {
        printf("\n--- MAIN MENU ---\n");
        printf("1. Sort / Reverse / Concatenate lists\n2. Stack using SLL\n");
        printf("3. Queue using SLL\n4. Exit\n");
        printf("Enter your choice: ");
        if (!readInt(&choice)) {
            printf("Invalid input\n");
            continue;
        }

        switch (choice) {
        case 1:
            listMenu();
            break;
        case 2:
            stackMenu();
            break;
        case 3:
            queueMenu();
            break;
        case 4:
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
