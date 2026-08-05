#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



void solve(int n, int K, int from = 1, int mid = 2, int to = 3) {
    if (1LL << (n - 1) == K) {
        cout << from << ' ' << to << '\n';
        return;
    }
    if (1LL << (n - 1) < K) {
        solve(n - 1, K - (1LL << (n - 1)), mid, from, to);
        return;
    }
    solve(n - 1, K, from, to, mid);
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, K; cin >> n >> K;

    solve(n, K);







    return 0;
}