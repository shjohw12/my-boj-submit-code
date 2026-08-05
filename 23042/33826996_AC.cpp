#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



const int mod = int(1e9) + 7;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    vector<int> A(n + 5);
    vector<int> cnt(30);
    for (int i = 1; i <= n; i++) {
        int a; cin >> a;
        for (int j = 0; j < 30; j++) {
            if (a & (1 << j)) {
                ++cnt[j];
            }
        }
    }


    for (int i = 0; i < 30; i++) {
        int x = n - cnt[i] + 1;
        A[x] += 1 << i;
    }

    int res = 1;

    for (int i = 1; i <= n; i++) {
        A[i] += A[i - 1];
        res = res * A[i] % mod;
    }

    cout << res << '\n';







    return 0;
}