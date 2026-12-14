    #include <stdio.h>
    #include <string.h>
    #include <stdlib.h>

    typedef struct Node {
        int key;
        struct Node *left, *right;
    } Node;

    Node *root = NULL;

    Node* createNode(int key) {
        Node *p = (Node *)malloc(sizeof(Node));
        p->key = key;
        p->left = p->right = NULL;
        return p;
    }

    Node* insert(Node *r, int k) {
        if (r == NULL) return createNode(k);
        if (k < r->key) r->left = insert(r->left, k);
        else if (k > r->key) r->right = insert(r->right, k);
        return r;                      // k da ton tai -> khong lam gi
    }

    Node* removeMin(Node *r) {         // go nut nho nhat, noi con phai len
        if (r->left == NULL) {
            Node* t = r->right;
            free(r);
            return t;
        }
        r->left = removeMin(r->left);
        return r;
    }

    Node* removeNode(Node *r, int k) {
        if (r == NULL) return NULL;
        if (k < r->key) r->left = removeNode(r->left, k);
        else if (k > r->key) r->right = removeNode(r->right, k);
        else {
            if (r->right != NULL) {
                Node* m = r->right;
                while (m->left) m = m->left;
                r->key = m->key;
                r->right = removeMin(r->right);
            } else {
                Node* t = r->left;
                free(r);
                return t;
            }

        }
        return r;
    }

    int first;

    void preOrder(Node *r) {
        if (r == NULL) return;
        if (!first) printf(" ");
        first = 0;
        printf("%d", r->key);
        preOrder(r->left);
        preOrder(r->right);
    }

    void postOrder(Node *r) {
        if (r == NULL) return;
        postOrder(r->left);
        postOrder(r->right);
        if (!first) printf(" ");
        first = 0;
        printf("%d", r->key);
    }

    void freeTree(Node *r) {
        if (r == NULL) return;
        freeTree(r->left);
        freeTree(r->right);
        free(r);
    }

    int main() {
        char command[20];
        int k;

        while (scanf("%19s", command) == 1) {
            if (strcmp(command, "#") == 0) break;

            if (strcmp(command, "insert") == 0) {
                scanf("%d", &k);
                root = insert(root, k);
            }
            else if (strcmp(command, "remove") == 0) {
                scanf("%d", &k);
                root = removeNode(root, k);
            }
            else if (strcmp(command, "preorder") == 0) {
                first = 1;
                preOrder(root);
                printf("\n");
            }
            else if (strcmp(command, "postorder") == 0) {
                first = 1;
                postOrder(root);
                printf("\n");
            }
        }

        freeTree(root);
        return 0;
    }