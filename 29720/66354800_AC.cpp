#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);


    int N, M, K; cin >> N >> M >> K;

    int mn = N - M * K;
    int mx = N - M * (K - 1) - 1;
    mn = max(mn, 0);

    cout << mn << ' ' << mx << '\n';

    return 0;
}