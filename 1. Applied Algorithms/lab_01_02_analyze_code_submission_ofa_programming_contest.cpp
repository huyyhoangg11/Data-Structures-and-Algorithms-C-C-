#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>

using namespace std;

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
    map<string, int> ERR;
    map<string, map<string, int> > user_problem;
    map<string, int> problem_point;

    vector<int> submit_times;

    int total = 0;
    int total_ERR = 0;


    while (cin >> type && type != "#") {
        string problem, time, status;
        int point;
        cin >> problem >> time >> status >> point;

        total++;

        submit_times.push_back(timeToSecond(time));

        if (status == "ERR") {
            total_ERR++;
            ERR[type]++;
        }

        int current = user_problem[type][problem];
        if (point > current) {
            problem_point[type] += (point - current);
            user_problem[type][problem] = point;
        }
    }

    sort(submit_times.begin(), submit_times.end());

    string query;

    while (cin >> query && query != "#") {
        if (query == "?total_number_submissions") {
            cout << total << "\n";
        }
        else if (query == "?number_error_submision") {
            cout << total_ERR << "\n";
        }
        else if (query == "?number_error_submision_of_user") {
            string user;
            cin >> user;
            cout << ERR[user] << "\n";
        }
        else if (query == "?total_point_of_user") {
            string user;
            cin >> user;
            cout << problem_point[user] << "\n";
        }
        else if (query == "?number_submission_period") {
            string Ftime, Etime;
            cin >> Ftime >> Etime;

            int from = timeToSecond(Ftime);
            int to = timeToSecond(Etime);

            auto it1 = lower_bound(submit_times.begin(), submit_times.end(), from);
            auto it2 = upper_bound(submit_times.begin(), submit_times.end(), to);

            cout << distance(it1, it2) << "\n";
        }
    }

    return 0;
}