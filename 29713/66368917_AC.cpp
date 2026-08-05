#include<bits/stdc++.h>
using namespace std;

const string target = "BRONZESILVER";

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    string S;
    cin >> N >> S;

    map<char, int> cnt;

    for (int i = 0; i < N; i++) {
        cnt[S[i]]++;
    }

    map<char, int> cnt2;

    for (int i = 0; i < target.size(); i++) {
        cnt2[target[i]]++;
    }

    int res = 9999;

    for (auto [k, v] : cnt2) {
        res = min(res, cnt[k] / v);
    }

    cout << res << '\n';


    return 0;
}