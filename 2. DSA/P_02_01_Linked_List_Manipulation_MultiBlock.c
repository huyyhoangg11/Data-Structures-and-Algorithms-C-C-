#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node{
    int key;
    struct Node* next;// point to the next element of the current element
}Node;

Node* h = NULL;

Node* makeNode(int v){
    Node* p = (Node*)malloc(sizeof(Node));
    p->key = v; p->next = NULL;
    return p;
}

Node* insertLast(Node* h, int v){
    if(h == NULL){
        return makeNode(v);
    }
    h->next = insertLast(h->next, v);
    return h;
}

Node* find(Node* h, int k){
    for(Node* p = h; p != NULL; p = p->next){
        if(p->key == k) return p;
    }
    return NULL;
}

void print(Node* h){
    Node* p = h;
    while(p != NULL){
        printf("%d ",p->key);
        p = p->next;
    }
    printf("\n");
}

Node* removeNode(Node* h, int v){
    if (h == NULL) return h;

    if (h->key == v) {
        Node* tmp = h;
        h = h->next;
        free(tmp);
        return h;
    }

    Node* p = h;

    while (p->next != NULL && p->next->key != v) {
        p = p->next;
    }

    if (p->next == NULL) return h;

    Node* tmp = p->next;
    p->next = tmp->next;
    free(tmp);
    return h;
}

Node* reverse(Node *h){
    Node* prev = NULL;
    Node* cur = h;
    Node* next = NULL;

    while (cur != NULL) {
        next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }

    return prev;
}

Node* addFirst(Node* h, int v){
    Node* p = makeNode(v);
    if(h == NULL) return p;
    p->next = h;
    return p;
}

Node* addBefore(Node* h, int u, int v){
    if (h == NULL) return h;

    if (h->key == v) {
        return addFirst(h, u);
    }

    Node* q = h;

    while (q->next != NULL && q->next->key != v) {
        q = q->next;
    }

    if (q->next == NULL) return h;

    Node* p = makeNode(u);

    p->next = q->next;
    q->next = p;

    return h;
}

Node* addAfter(Node* h, int u, int v) {
    Node* q = find(h, v);

    if (q == NULL) return h;

    Node* p = makeNode(u);

    p->next = q->next;
    q->next = p;

    return h;
}

void solve(){
    int n;
    scanf("%d",&n);
    for(int i = 1; i <= n; i++){
        int k;
        scanf("%d",&k);
        h = insertLast(h,k);
    }
    while(1){
        char cmd[256];
        scanf("%s",cmd);

        if(strcmp(cmd,"#") == 0) break;

        if(strcmp(cmd,"addlast") == 0){
            int k;
            scanf("%d",&k);
            if(find(h,k) == NULL)  h = insertLast(h,k);
        }
        else if(strcmp(cmd,"addfirst") == 0){
            int k;
            scanf("%d",&k);
            if(find(h,k) == NULL)   h = addFirst(h,k);
        }
        else if(strcmp(cmd,"addafter") == 0){
            int u, v;
            scanf("%d%d",&u,&v);
            if(find(h,u) == NULL)   h = addAfter(h,u,v);
        }
        else if(strcmp(cmd,"addbefore") == 0){
            int u, v;
            scanf("%d%d",&u,&v);
            if(find(h,u) == NULL)   h = addBefore(h,u,v);
        }
        else if(strcmp(cmd,"remove") == 0){
            int k;
            scanf("%d",&k);
            h = removeNode(h,k);
        }
        else if(strcmp(cmd,"reverse") == 0){
            h = reverse(h);
        }
    }

}

int main(){
    solve();
    print(h);
    return 0;
}
