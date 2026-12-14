#include <iostream>
#include <string>

using namespace std;

struct Node {
    string from;
    int duration;
    int nbCall;
    Node* right;
    Node* left;
};

Node* makeNode(string from1, int duration, int nbCall) {
    Node* p = new Node;
    p->from = from1;
    p->duration = duration;
    p->nbCall = nbCall;
    p->right = NULL;
    p->left = NULL;
    return p;
}

Node* insert(string from, int duration, int nbCall, Node* r) {
    if (r == NULL) {
        return makeNode(from, duration, nbCall);
    }

    if (from == r->from) {
        r->duration += duration;
        r->nbCall += nbCall;
    }

    else if (from < r->from) {
        r->left = insert(from, duration, nbCall, r->left);
    }
    else {
        r->right = insert(from, duration, nbCall, r->right);
    }

    return r;
}

Node* find(string number, Node* r) {
    if (r == NULL) return NULL;
    if (number == r->from) return r;
    if (number < r->from) return find(number, r->left);
    return find(number, r->right);
}

bool check_number(string from) {
    if (from.length() != 10) return false;
    for ( char c : from) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

int timetoSecond(string time) {
    int h = stoi(time.substr(0, 2));
    int m = stoi(time.substr(3, 2));
    int d = stoi(time.substr(6, 2));
    return h*3600 + m*60 + d;
}

int main(){
    string type;
    Node* root = NULL;
    int total = 0;
    bool check = true;

    while (cin >> type && type != "#") {
        if (type == "call") {
            string from, to, date, ftime, etime;
            cin >> from >> to >> date >> ftime >> etime;

            total++;

            if (check_number(from) != true || check_number(to) != true) {
                check = false;
            }

            int callDuration = timetoSecond(etime) - timetoSecond(ftime);

            root = insert(from, callDuration, 1 ,root);
        }
    }

    while (cin >> type && type != "#") {
        if (type == "?check_phone_number") {
            cout << (check ? 1 : 0) << "\n";
        }
        else if (type == "?number_total_calls") {
            cout << total << "\n";
        }
        else if (type == "?number_calls_from") {
            string phone;
            cin >> phone;
            Node* result = find(phone, root);
            cout << (result != NULL ? result->nbCall : 0) << "\n";
        }
        else if (type == "?count_time_calls_from") {
            string phone;
            cin >> phone;
            Node* result = find(phone, root);
            cout << (result != NULL ? result->duration : 0) << "\n";
        }
    }
    return 0;
}