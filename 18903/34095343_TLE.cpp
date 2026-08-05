#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,fma")
#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int mod = int(1e6) + 3;

int A[1001001];

int K, r;

using Z = vector<array<int, 10>>;

const array<int, 10> O = { 0,0,0,0,0,0,0,0,0,0 };

void add(int &a, int b) {
    a += b;
    if (a >= mod) {
        a -= mod;
    }
    if (a < 0) {
        a += mod;
    }
}

Z solve(int le, int ri) {
    if (le == ri) {
        Z ret(3005, O);
        ret[0][0] = ret[1][A[le]] = 1;
        return ret;
    }


    int mid = (le + ri) / 2;
    Z lret = solve(le, mid);
    Z rret = solve(mid + 1, ri);

    Z ret(3005, O);

    for (int i = 0; i <= K; i++) {
        for (int j = 0; j < r; j++) {
            if (lret[i][j] == 0) {
                continue;
            }
            for (int k = 0; i + k <= K; k++) {
                for (int l = 0; l < r; l++) {
                    int m = j + l;
                    if (m >= r) {
                        m -= r;
                    }
                    add(ret[i + k][m], ll(lret[i][j]) * rret[k][l] % mod);
                }
            }
        }
    }

    return ret;
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin >> n >> K >> r;

    for (int i = 1; i <= n; i++) {
        cin >> A[i];
        A[i] %= r;
    }

    Z res = solve(1, n);

    cout << res[K][0] << '\n';



    return 0;
}