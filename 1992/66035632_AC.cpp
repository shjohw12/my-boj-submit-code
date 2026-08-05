#include <bits/stdc++.h>

using namespace std;

string grid[64];

// <하얀색, 파란색>
string solve(int top, int bot, int le, int ri) {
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
        if (grid[top][le] == '0') {
            return "0";
        }
        return "1";
    }

    int se_half = (top + bot) / 2;
    int ga_half = (le + ri) / 2;

    string res = "(";

    auto ret = solve(top, se_half, le, ga_half);
    res += ret;

    ret = solve(top, se_half, ga_half + 1, ri);
    res += ret;

    ret = solve(se_half + 1, bot, le, ga_half);
    res += ret;

    ret = solve(se_half + 1, bot, ga_half + 1, ri);
    res += ret;

    res += ")";

    return res;
}

int main() {
#ifdef LOCAL
    freopen("01.in", "r", stdin);
#endif

    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;
    for (int i = 0; i < N; i++) {
        cin >> grid[i];
    }

    auto res = solve(0, N - 1, 0, N - 1);

    cout << res << '\n';
    return 0;
}
