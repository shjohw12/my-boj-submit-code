#include<bits/stdc++.h>
using namespace std;

const int mod = (int)(1e9) + 7;

int grid[2002][2002];

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, M; cin >> N >> M;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cin >> grid[i][j];
        }
    }

    vector<int> co(M);

    for (int j = 0; j < M; j++) {
        for (int i = 0; i < N; i++) {
            co[j] += grid[i][j];
        }
    }

    int A; cin >> A;

    long long res = 0;
    long long sum = 0;

    for (int l = 0, r = -1;;) {
        while (r - l + 1 < A) {
            ++r;
            sum += co[r];
        }
        res = max(res, sum);

        if (r == M - 1) {
            break;
        }

        sum -= co[l];
        ++l;
    }

    cout << res << '\n';



    return 0;
}