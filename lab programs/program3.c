/*
 * Program 3: Linear Queue and Circular Queue using arrays
 * Operations on each: Insert, Delete, Display
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX 5

/* Linear queue */
int lq[MAX];
int lfront = -1, lrear = -1;

/* Circular queue */
int cq[MAX];
int cfront = -1, crear = -1;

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

/* ---------- Linear queue ---------- */

void linearInsert(int item)
{
    if (lrear == MAX - 1) {
        printf("Linear Queue Overflow!\n");
        return;
    }
    if (lfront == -1)
        lfront = 0;
    lq[++lrear] = item;
    printf("%d inserted\n", item);
}

void linearDelete(void)
{
    if (lfront == -1) {
        printf("Linear Queue Underflow!\n");
        return;
    }
    printf("Deleted element: %d\n", lq[lfront]);
    if (lfront == lrear)
        lfront = lrear = -1; /* queue became empty */
    else
        lfront++;
}

void linearDisplay(void)
{
    int i;
    if (lfront == -1) {
        printf("Linear Queue is empty\n");
        return;
    }
    printf("Linear Queue: ");
    for (i = lfront; i <= lrear; i++)
        printf("%d ", lq[i]);
    printf("\n");
}

/* ---------- Circular queue ---------- */

void circularInsert(int item)
{
    if ((crear + 1) % MAX == cfront) {
        printf("Circular Queue Overflow!\n");
        return;
    }
    if (cfront == -1)
        cfront = 0;
    crear = (crear + 1) % MAX;
    cq[crear] = item;
    printf("%d inserted\n", item);
}

void circularDelete(void)
{
    if (cfront == -1) {
        printf("Circular Queue Underflow!\n");
        return;
    }
    printf("Deleted element: %d\n", cq[cfront]);
    if (cfront == crear)
        cfront = crear = -1; /* queue became empty */
    else
        cfront = (cfront + 1) % MAX;
}

void circularDisplay(void)
{
    int i;
    if (cfront == -1) {
        printf("Circular Queue is empty\n");
        return;
    }
    printf("Circular Queue: ");
    for (i = cfront; ; i = (i + 1) % MAX) {
        printf("%d ", cq[i]);
        if (i == crear)
            break;
    }
    printf("\n");
}

/* ---------- Menus ---------- */

void queueMenu(int circular)
{
    int choice, item;
    const char *name = circular ? "CIRCULAR QUEUE" : "LINEAR QUEUE";

    while (1) {
        printf("\n--- %s ---\n", name);
        printf("1. Insert\n2. Delete\n3. Display\n4. Back to main menu\n");
        printf("Enter your choice: ");
        if (!readInt(&choice)) {
            printf("Invalid input\n");
            continue;
        }

        switch (choice) {
        case 1:
            printf("Enter element to insert: ");
            if (!readInt(&item)) {
                printf("Invalid input\n");
                break;
            }
            if (circular)
                circularInsert(item);
            else
                linearInsert(item);
            break;
        case 2:
            if (circular)
                circularDelete();
            else
                linearDelete();
            break;
        case 3:
            if (circular)
                circularDisplay();
            else
                linearDisplay();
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
        printf("1. Linear Queue\n2. Circular Queue\n3. Exit\n");
        printf("Enter your choice: ");
        if (!readInt(&choice)) {
            printf("Invalid input\n");
            continue;
        }

        switch (choice) {
        case 1:
            queueMenu(0);
            break;
        case 2:
            queueMenu(1);
            break;
        case 3:
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
