#include <bits/stdc++.h>

using namespace std;

int grid[128][128];

// <하얀색, 파란색>
pair<int, int> solve(int top, int bot, int le, int ri) {
    bool ok = true;
    for (int i = top; i <= bot; i++) {
        for (int j = le; j <= ri; j++) {
            if (grid[i][j] != grid[top][le]) {
                ok = false;
                break;
            }
        }
    }
    if (ok) {
        if (grid[top][le] == 0) {
            return pair(1, 0);
        }
        return pair(0, 1);
    }

    int se_half = (top + bot) / 2;
    int ga_half = (le + ri) / 2;

    int white = 0;
    int blue = 0;

    pair<int, int> ret = solve(top, se_half, le, ga_half);
    white += ret.first;
    blue += ret.second;

    ret = solve(top, se_half, ga_half + 1, ri);
    white += ret.first;
    blue += ret.second;

    ret = solve(se_half + 1, bot, le, ga_half);
    white += ret.first;
    blue += ret.second;

    ret = solve(se_half + 1, bot, ga_half + 1, ri);
    white += ret.first;
    blue += ret.second;

    return pair(white, blue);
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> grid[i][j];
        }
    }

    pair<int, int> res = solve(0, N - 1, 0, N - 1);

    cout << res.first << '\n' << res.second << '\n';
    return 0;
}