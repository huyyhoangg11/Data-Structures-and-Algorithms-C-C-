#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int data;
    struct Node *next;
}Node;

Node* h = NULL;

Node* makeNode(int d) {
    Node* q = (Node*)malloc(sizeof(Node));
    q->data = d;
    q->next = NULL;
    return q;
}

Node* insertLast(Node* h, int d) {
    if (h == NULL) return makeNode(d);
    h->next = insertLast(h->next, d);
    return h;
}

Node* find(Node* h, int d) {
    Node* q = h;
    while (q != NULL) {
        if (q->data == d) {
            return q;
        }

        q = q->next;
    }

    return NULL;
}

void printNode(Node* h) {
    for (Node* q = h; q != NULL; q = q->next) {
        printf("%d ", q->data);
    }
}

Node* addFirst(Node* h, int d) {
    Node* q = makeNode(d);
    if (h == NULL) return q;
    q->next = h;
    return q;
}

Node* addAfter(Node* h, int d, int x) {
    Node* q = find(h, x);
    if (q == NULL) return h;

    Node* p = makeNode(d);
    p->next = q->next;
    q->next = p;
    return h;
}

Node* addBefore(Node* h, int d, int x) {
    if (h == NULL) return h;

    if (h-> data == x) {
        return addFirst(h, d);
    }

    Node* tmp = h;
    while (tmp->next != NULL && tmp->next->data != x) {
        tmp = tmp->next;
    }

    if (tmp->next == NULL) {
        return h;
    }

    Node* q = makeNode(d);
    q->next = tmp->next;
    tmp->next = q;
    return h;
}

Node* removeNode(Node* h, int d) {
    if (h == NULL) return h;

    if (h->data == d) {
        Node* tmp = h;
        h = h->next;
        free(tmp);
        return h;
    }

    Node* tmp = h;

    while (tmp->next != NULL && tmp->next->data != d) {
        tmp = tmp->next;
    }

    if (tmp->next == NULL) {
        return h;
    }

    Node* q = tmp->next;
    tmp->next = q->next;
    free(q);
    return h;
}

Node* reverse(Node* h) {
    Node* prev = NULL;
    Node* curr = h;
    Node* last = NULL;

    while (curr != NULL) {
        last = curr->next;
        curr->next = prev;
        prev = curr;
        curr = last;
    }

    return prev;
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int d;
        scanf("%d", &d);
        h = insertLast(h, d);
    }

    while (1) {
        char type[256];
        scanf("%s", type);
        if (strcmp(type, "#") == 0) break;

        if (strcmp(type, "addlast") == 0) {
            int d;
            scanf("%d", &d);
            if (find(h, d) == NULL) h = insertLast(h, d);
        }

        if (strcmp(type, "addfirst") == 0) {
            int d;
            scanf("%d", &d);
            if (find(h, d) == NULL) h = addFirst(h, d);
        }

        if (strcmp(type, "addafter") == 0) {
            int d, x;
            scanf("%d %d", &d, &x);
            if (find(h, d) == NULL) h = addAfter(h, d, x);
        }

        if (strcmp(type, "addbefore") == 0) {
            int d, x;
            scanf("%d %d", &d, &x);
            if (find(h, d) == NULL) h = addBefore(h, d, x);
        }

        if ( strcmp(type, "remove") == 0) {
            int d;
            scanf("%d", &d);
            h = removeNode(h, d);
        }

        if (strcmp(type, "reverse") == 0) {
            h = reverse(h);
        }
    }

    printNode(h);
    return 0;
}