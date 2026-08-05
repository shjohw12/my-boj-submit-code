#include <bits/stdc++.h>

#define int ll
using namespace std;
using ll = long long;

const int INF = 1e9;

int N;

const char match[] = {'A', 'B', 'C'};

vector<pair<char, char>> res;

void abc(int first, int second, int third, int n) {
    if (n == 0) {
        return;
    }
    if (n == 1) {
        res.emplace_back(match[first], match[third]);
        return;
    }
    abc(first, third, second, n - 1);
    res.emplace_back(match[first], match[third]);
    //    first -> third
    abc(second, first, third, n - 1);
}

void solve(int first, int second, int third, int n) {
    if (n == 0) {
        return;
    }

    if (n == 1) {
        res.emplace_back(match[first], 'D');
        return;
    }

    abc(first, second, third, n - 2);
    res.emplace_back(match[first], match[second]);
    res.emplace_back(match[first], 'D');
    res.emplace_back(match[second], 'D');

    solve(third, first, second, n - 2);
}


signed main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N;
    solve(0, 1, 2, N);

    cout << (int) ((res).size()) << '\n';
    for (auto [a, b]: res) {
        cout << a << ' ' << b << '\n';
    }

    return 0;
}