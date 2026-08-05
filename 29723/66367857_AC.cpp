#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, M, K; cin >> N >> M >> K;

    map<string, int> mp;

    for (int i = 0; i < N; i++) {
        string S; cin >> S;
        int score; cin >> score;
        mp[S] = score;
    }

    int mn = 0;

    for (int i = 0; i < K; i++) {
        string S; cin >> S;
        mn += mp[S];
        mp.erase(S);
    }


    vector<int> ord;

    for (auto [_, v] : mp) {
        ord.push_back(v);
    }

    sort(ord.begin(), ord.end(), greater<>());

    auto rord = ord;
    reverse(rord.begin(), rord.end());

    M -= K;

    int mx = mn;

    for (int i = 0; i < M; i++) {
        mn += rord[i];
        mx += ord[i];
    }

    cout << mn << ' ' << mx << '\n';


    return 0;
}