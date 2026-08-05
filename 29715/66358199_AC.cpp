#include<bits/stdc++.h>
using namespace std;

long long p(int n, int r) {
    long long ret = 1;
    if (n == 0 || r == 0) {
        return ret;
    }
    for (int i = 0; i < r; i++) {
        ret *= n;
        --n;
    }
    return ret;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);


    int N, M;
    cin >> N >> M;
    int X, Y;
    cin >> X >> Y;

    int u = 9;
    int v = 0;

    for (int i = 0; i < M; i++) {
        int a, b; cin >> a >> b;
        if (a == 0) {
            ++v;
        }
        else {
            --N;
            --u;
        }
    }

    // cout << N << ' ' << u << ' ' << v << '\n';


    long long mx = p(N, v) * p(u - v, N - v);

    cout << (mx - 1) / 3 * Y + mx * X << '\n';





    return 0;
}