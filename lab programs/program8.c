/*
 * Program 8: Binary Search Tree
 * Operations: Construct BST, In-order, Pre-order and Post-order traversal,
 *             Display elements
 * Duplicate values are ignored.
 */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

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
    node->left = node->right = NULL;
    return node;
}

struct Node *insert(struct Node *root, int data)
{
    if (root == NULL)
        return newNode(data);
    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);
    else
        printf("Duplicate value %d ignored\n", data);
    return root;
}

void inorder(struct Node *root)
{
    if (root == NULL)
        return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(struct Node *root)
{
    if (root == NULL)
        return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(struct Node *root)
{
    if (root == NULL)
        return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

/* Prints the tree sideways: root on the left, right subtree above it. */
void displayTree(struct Node *root, int level)
{
    int i;
    if (root == NULL)
        return;
    displayTree(root->right, level + 1);
    for (i = 0; i < level; i++)
        printf("      ");
    printf("%d\n", root->data);
    displayTree(root->left, level + 1);
}

int main(void)
{
    struct Node *root = NULL;
    int choice, n, i, data;

    while (1) {
        printf("\n--- BINARY SEARCH TREE ---\n");
        printf("1. Construct BST\n2. In-order traversal\n3. Pre-order traversal\n");
        printf("4. Post-order traversal\n5. Display elements\n6. Exit\n");
        printf("Enter your choice: ");
        if (!readInt(&choice)) {
            printf("Invalid input\n");
            continue;
        }

        switch (choice) {
        case 1:
            printf("Enter number of elements: ");
            if (!readInt(&n) || n < 0) {
                printf("Invalid input\n");
                break;
            }
            printf("Enter %d elements: ", n);
            for (i = 0; i < n; i++) {
                if (!readInt(&data)) {
                    printf("Invalid input\n");
                    break;
                }
                root = insert(root, data);
            }
            break;
        case 2:
            if (root == NULL) {
                printf("Tree is empty\n");
                break;
            }
            printf("In-order: ");
            inorder(root);
            printf("\n");
            break;
        case 3:
            if (root == NULL) {
                printf("Tree is empty\n");
                break;
            }
            printf("Pre-order: ");
            preorder(root);
            printf("\n");
            break;
        case 4:
            if (root == NULL) {
                printf("Tree is empty\n");
                break;
            }
            printf("Post-order: ");
            postorder(root);
            printf("\n");
            break;
        case 5:
            if (root == NULL) {
                printf("Tree is empty\n");
                break;
            }
            printf("Tree (rotated 90 degrees, root on the left):\n");
            displayTree(root, 0);
            break;
        case 6:
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
