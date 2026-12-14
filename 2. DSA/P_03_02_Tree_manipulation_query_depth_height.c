#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int id;
    struct Node *firstChild;
    struct Node *nextSibling;
}Node;

Node *root = NULL;

Node *createNode(int id) {
    Node *p = (Node *)malloc(sizeof(Node));
    p->id = id;
    p->firstChild = NULL;
    p->nextSibling = NULL;
    return p;
}

Node *findNode(Node *root, int id) {
    if (root == NULL) return NULL;
    if (root->id == id) return root;

    Node *p = root->firstChild;

    while (p != NULL) {
        Node* result = findNode(p, id);

        if (result != NULL) return result;

        p = p->nextSibling;
    }

    return NULL;
}

void makeRoot(int u) {
    root = createNode(u);
}


void insertNode(int u, int v) {
    Node* parent = findNode(root, v);

    if (parent == NULL) return;

    Node* newNode = createNode(u);

    if (parent->firstChild == NULL) {
        parent->firstChild = newNode;
    } else {
        Node* p = parent->firstChild;

        while (p->nextSibling != NULL)
            p = p->nextSibling;

        p->nextSibling = newNode;
    }
}

void preOrder(Node *root) {
    if (root == NULL) return;

    printf("%d ", root->id);

    Node *p = root->firstChild;

    while (p != NULL) {
        preOrder(p);
        p = p->nextSibling;
    }
}

void inOrder(Node *root) {
    if (root == NULL) return;

    Node *p = root->firstChild;

    if (p != NULL) {
        inOrder(p);
        p = p->nextSibling;
    }

    printf("%d ", root->id);

    while (p != NULL) {
        inOrder(p);
        p = p->nextSibling;
    }
}

void postOrder(Node *root) {
    if (root == NULL)
        return;

    Node *p = root->firstChild;

    while (p != NULL) {
        postOrder(p);
        p = p->nextSibling;
    }

    printf("%d ", root->id);
}

void freeTree(Node *root) {
    if (root == NULL)
        return;

    Node *p = root->firstChild;

    while (p != NULL) {
        Node *next = p->nextSibling;
        freeTree(p);
        p = next;
    }

    free(root);
}

int height(Node *root) {
    if (root == NULL) return 0;

    int maxHeight = 0;

    Node *p = root->firstChild;

    while (p != NULL) {
        int h = height(p);

        if (h > maxHeight)
            maxHeight = h;

        p = p->nextSibling;
    }

    return maxHeight + 1;
}

// Tinh do sau cua node
int depth(Node *root, int id, int d) {
    if (root == NULL) return -1;

    if (root->id == id)
        return d;

    Node *p = root->firstChild;

    while (p != NULL) {
        int result = depth(p, id, d + 1);

        if (result != -1)
            return result;

        p = p->nextSibling;
    }

    return -1;
}

int main() {
    char command[20];
    int u, v;

    while (scanf("%s", command) == 1) {

        if (strcmp(command, "*") == 0)
            break;

        if (strcmp(command, "MakeRoot") == 0) {
            scanf("%d", &u);
            makeRoot(u);
        }

        else if (strcmp(command, "Insert") == 0) {
            scanf("%d%d", &u, &v);
            insertNode(u, v);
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
        else if (strcmp(command, "Height") == 0) {
            scanf("%d", &u);

            Node *p = findNode(root, u);

            if (p != NULL)
                printf("%d\n", height(p));
        }

        else if (strcmp(command, "Depth") == 0) {
            scanf("%d", &u);

            printf("%d\n", depth(root, u, 1));
        }
    }

    freeTree(root);

    return 0;
}