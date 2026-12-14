#include <iostream>
#include <vector>
#include <string>
#include <map>

using namespace std;

bool check_number(string phone) {
    if (phone.length() != 10 ) return false;
    for (char c : phone) {
        if ( c < '0' || c > '9') return false;
    }
    return true;
}

int timeToSecond(string t) {
    int h = stoi(t.substr(0, 2));
    int m = stoi(t.substr(3, 2));
    int s = stoi(t.substr(6, 2));
    return h * 3600 + m * 60 + s;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string type;
    map<string, int> numberCalls;
    map<string, int> timeCall;

    int total = 0;
    bool check = true;

    while (cin >> type && type != "#") {
        if (type == "call") {
            string from, to, date, ftime, etime;
            cin >> from >> to >> date >> ftime >> etime;

            total++;

            if (!check_number(from) || !check_number(to) ) check = false;

            numberCalls[from] ++;
            timeCall[from] += ( timeToSecond(etime) - timeToSecond(ftime) );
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
            cout << numberCalls[phone] << "\n";
        }
        else if (type == "?count_time_calls_from") {
            string phone;
            cin >> phone;
            cout << timeCall[phone] << "\n";
        }
    }

    return 0;
}