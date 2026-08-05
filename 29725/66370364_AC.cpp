#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);


    vector<string> grid(8);

    for (auto &x : grid) {
        cin >> x;
    }

    map<char, int> score;
    score['p'] = -1; score['P'] = 1;
    score['n'] = -3; score['N'] = 3;
    score['b'] = -3; score['B'] = 3;
    score['r'] = -5; score['R'] = 5;
    score['q'] = -9; score['Q'] = 9;

    int res = 0;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            char ch = grid[i][j];
            res += score[ch];
        }
    }

    cout << res << '\n';


    return 0;
}