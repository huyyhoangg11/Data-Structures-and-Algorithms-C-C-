#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char data;
    struct Node* next;
} Node;

Node* top = NULL;

Node* makeNode(char c) {
    Node* p = (Node*)malloc(sizeof(Node));
    p->data = c;
    p->next = NULL;
    return p;
}

void push(char c) {
    Node* p = makeNode(c);
    p->next = top;
    top = p;
}

char peek() {
    if (top == NULL) return '\0';
    return top->data;
}

void pop() {
    if (top == NULL) return;

    Node* p = top;
    top = top->next;
    free(p);

}

int isEmpty() {
    return top == NULL;
}

int main() {
    char c;

    while (scanf("%c", &c) == 1 && c != '\n') {
        if (c == '(' || c == '{' || c == '[') push(c);

        else if (c == ')' || c == '}' || c == ']') {
            if (isEmpty()) {
                printf("0");
                return 0;
            }

            if (c == ')' && peek() != '(') {
                printf("0");
                return 0;
            }

            if (c == '}' && peek() != '{') {
                printf("0");
                return 0;
            }

            if (c == ']' && peek() != '[') {
                printf("0");
                return 0;
            }

            pop();
        }
    }

    if (isEmpty()) {
        printf("1");
    } else {
        printf("0");
    }
    return 0;
}