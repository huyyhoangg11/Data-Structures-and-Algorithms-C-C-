
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAXN 50000
#define HASH_SIZE 131071

typedef struct Node {
    int id;
    int height;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct {
    Node *node;
    int visited;
} StackItem;

Node *root = NULL;
Node *hashTable[HASH_SIZE];

int nodeCount = 0;

// Hash function
unsigned int hash(int id) {
    uint32_t x = (uint32_t)id;
    return (x * 2654435761u) % HASH_SIZE;
}

// Find node by ID
Node *findNode(int id) {
    unsigned int pos = hash(id);

    while (hashTable[pos] != NULL) {
        if (hashTable[pos]->id == id)
            return hashTable[pos];

        pos = (pos + 1) % HASH_SIZE;
    }

    return NULL;
}

// Create and register a node
Node *createNode(int id) {
    Node *p = (Node *)malloc(sizeof(Node));

    p->id = id;
    p->height = 0;
    p->left = NULL;
    p->right = NULL;

    unsigned int pos = hash(id);

    while (hashTable[pos] != NULL)
        pos = (pos + 1) % HASH_SIZE;

    hashTable[pos] = p;
    nodeCount++;

    return p;
}

// Make root
void makeRoot(int u) {
    if (root == NULL)
        root = createNode(u);
}

// Add left child
void addLeft(int u, int v) {
    if (findNode(u) != NULL)
        return;

    Node *parent = findNode(v);

    if (parent == NULL || parent->left != NULL)
        return;

    parent->left = createNode(u);
}

// Add right child
void addRight(int u, int v) {
    if (findNode(u) != NULL)
        return;

    Node *parent = findNode(v);

    if (parent == NULL || parent->right != NULL)
        return;

    parent->right = createNode(u);
}

// Calculate height and check balance
void calculate(void) {
    if (root == NULL) {
        printf("1 0\n");
        return;
    }

    StackItem *stack = malloc(
        (2 * MAXN + 5) * sizeof(StackItem)
    );

    int top = -1;
    int balanced = 1;

    // Push root
    stack[++top] = (StackItem){root, 0};

    while (top >= 0) {
        StackItem item = stack[top--];
        Node *p = item.node;

        if (item.visited == 0) {
            // Process children before parent
            stack[++top] = (StackItem){p, 1};

            if (p->right != NULL)
                stack[++top] = (StackItem){p->right, 0};

            if (p->left != NULL)
                stack[++top] = (StackItem){p->left, 0};
        } else {
            // Both children have their heights
            int lh = (p->left == NULL)
                     ? 0 : p->left->height;

            int rh = (p->right == NULL)
                     ? 0 : p->right->height;

            if (abs(lh - rh) > 1)
                balanced = 0;

            p->height = 1 + (lh > rh ? lh : rh);
        }
    }

    printf("%d %d\n", balanced, root->height);

    free(stack);
}

int main(void) {
    char command[20];
    int u, v;

    while (scanf("%19s", command) == 1) {
        if (strcmp(command, "*") == 0)
            break;

        if (strcmp(command, "MakeRoot") == 0) {
            scanf("%d", &u);
            makeRoot(u);
        }
        else if (strcmp(command, "AddLeft") == 0) {
            scanf("%d%d", &u, &v);
            addLeft(u, v);
        }
        else if (strcmp(command, "AddRight") == 0) {
            scanf("%d%d", &u, &v);
            addRight(u, v);
        }
    }

    calculate();

    return 0;
}

