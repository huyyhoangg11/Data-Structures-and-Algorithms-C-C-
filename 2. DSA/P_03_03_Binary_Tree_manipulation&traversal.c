#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Node {
    int id;
    struct Node *left;
    struct Node *right;
} Node;

Node *root = NULL;

Node* createNode(int id) {
    Node* p = (Node *)malloc(sizeof(Node));
    p->id = id;
    p->left = NULL;
    p->right = NULL;
    return p;
}

Node* findNode(Node *root, int id) {
    if (root == NULL) return NULL;
    if (root->id == id) return root;
    Node *p = findNode(root->left, id);
    if (p != NULL) return p;
    return findNode(root->right, id);
}

int exists(int id) {
    return findNode(root, id) != NULL;
}

void makeRoot(int u) {
    root = createNode(u);
}

void addLeft(int u, int v) {
    if (exists(u)) return;

    Node *parent = findNode(root, v);

    if (parent == NULL || parent->left != NULL)
        return;

    parent->left = createNode(u);
}

void addRight(int u, int v) {
    if (exists(u)) return;

    Node *parent = findNode(root, v);

    if (parent == NULL || parent->right != NULL)
        return;

    parent->right = createNode(u);
}

void preOrder(Node *root) {
    if (root == NULL) return;

    printf("%d ", root->id);

    preOrder(root->left);
    preOrder(root->right);
}

void inOrder(Node *root) {
    if (root == NULL) return;

    inOrder(root->left);

    printf("%d ", root->id);

    inOrder(root->right);
}

void postOrder(Node *root) {
    if (root == NULL) return;

    postOrder(root->left);
    postOrder(root->right);

    printf("%d ", root->id);
}

void freeTree(Node *root) {
    if (root == NULL) return;

    freeTree(root->left);
    freeTree(root->right);

    free(root);
}

int main() {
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

        else if (strcmp(command, "PreOrder") == 0) {
            preOrder(root);
            printf("\n");
        }

        else if (strcmp(command, "InOrder") == 0) {
            inOrder(root);
            printf("\n");
        }

        else if (strcmp(command, "PostOrder") == 0) {
            postOrder(root);
            printf("\n");
        }
    }

    freeTree(root);

    return 0;
}