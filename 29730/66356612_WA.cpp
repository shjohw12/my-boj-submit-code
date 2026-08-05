#include<bits/stdc++.h>
using namespace std;

const string link = "boj.kr/";

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    vector<int> boj;
    vector<string> others;

    int N; cin >> N;
    cin >> ws;
    while (N--) {
        string S;
        getline(cin, S);
        if (S.size() >= 8 && S.substr(0, 7) == link) {
            boj.push_back(stoi(S.substr(7)));
        }
        else {
            others.push_back(S);
        }
    }

    sort(boj.begin(), boj.end());
    sort(others.begin(), others.begin(), [](string &i, string &j) {
        if (i.size() != j.size()) {
            return i.size() < j.size();
        }
        return i < j;
    });

    for (auto x : others) {
        cout << x << '\n';
    }
    for (auto x : boj) {
        cout << link + to_string(x) << '\n';
    }



    return 0;
}