/*
 * Program 10: Hashing with linear probing
 * N employee records, each identified by a 4-digit key K, are stored in a
 * hash table HT of m memory locations (addresses 0 to m-1).
 * Hash function: H(K) = K mod m
 * Collisions are resolved using linear probing.
 */
#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 100
#define EMPTY -1

int HT[MAXSIZE];
int m;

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

int hash(int key)
{
    return key % m;
}

/* Returns 1 if inserted, 0 if the table is full. */
int insert(int key)
{
    int start = hash(key);
    int i, addr;

    for (i = 0; i < m; i++) {
        addr = (start + i) % m;
        if (HT[addr] == EMPTY) {
            HT[addr] = key;
            if (i == 0)
                printf("Key %d stored at address %d\n", key, addr);
            else
                printf("Collision at %d: key %d stored at address %d\n", start, key, addr);
            return 1;
        }
    }
    return 0;
}

void display(void)
{
    int i;

    printf("\nHash Table\n");
    printf("Address   Key\n");
    printf("-------   ----\n");
    for (i = 0; i < m; i++) {
        if (HT[i] == EMPTY)
            printf("%7d   --\n", i);
        else
            printf("%7d   %04d\n", i, HT[i]);
    }
}

int main(void)
{
    int n, i, key;

    printf("Enter size of hash table m (1-%d): ", MAXSIZE);
    if (!readInt(&m) || m < 1 || m > MAXSIZE) {
        printf("Invalid table size\n");
        return 1;
    }
    for (i = 0; i < m; i++)
        HT[i] = EMPTY;

    printf("Enter number of employee records N: ");
    if (!readInt(&n) || n < 0) {
        printf("Invalid number of records\n");
        return 1;
    }

    for (i = 1; i <= n; i++) {
        printf("Enter 4-digit key for employee %d: ", i);
        if (!readInt(&key) || key < 0 || key > 9999) {
            printf("Invalid key, please enter a value from 0000 to 9999\n");
            i--;
            continue;
        }
        if (!insert(key)) {
            printf("Hash table is full! Remaining records cannot be stored.\n");
            break;
        }
    }

    display();
    return 0;
}
