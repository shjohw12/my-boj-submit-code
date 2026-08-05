#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int mod = int(1e9) + 7;
const int MAXN = 1001001;

int fact[MAXN + 5] = { 1,1 };
int inv[MAXN + 5] = { 1,1 };
int fact_inv[MAXN + 5] = { 1,1 };

int mbs[MAXN + 5];

void init() {
    mbs[1] = 1;
    for (int i = 1; i <= MAXN; i++) {
        for (int j = i * 2; j <= MAXN; j += i) {
            mbs[j] -= mbs[i];
        }
    }
    for (int i = 2; i <= MAXN; i++) {
        fact[i] = ll(fact[i - 1]) * i % mod;
    }
    for (int i = 2; i <= MAXN; i++) {
        inv[i] = ll(inv[mod % i]) * (mod - mod / i) % mod;
    }
    for (int i = 2; i <= MAXN; i++) {
        fact_inv[i] = ll(fact_inv[i - 1]) * inv[i] % mod;
    }
}

int comb(int n, int r) {
    return n >= r && r >= 0 ? ll(fact[n]) * fact_inv[n - r] % mod * fact_inv[r] % mod : 0;
}

int perm(int n, int r) {
    return n >= r && r >= 0 ? ll(fact[n]) * fact_inv[n - r] % mod : 0;
}


int cnt[1001001];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    init();


    int n, K; cin >> n >> K;

    int res = comb(n, K);

    for (int i = 1; i <= n; i++) {
        int a; cin >> a;
        for (int j = 1; j * j <= a; ++j) {
            if (a % j == 0) {
                ++cnt[j];
                if (j * j != a) {
                    ++cnt[a / j];
                }
            }
        }
    }

    for (int i = 2; i < MAXN; i++) {
        if (mbs[i] == 0) {
            continue;
        }
        if (mbs[i] == 1) {
            res += comb(cnt[i], K);
            if (res >= mod) {
                res -= mod;
            }
        }
        else {
            res -= comb(cnt[i], K);
            if (res < 0) {
                res += mod;
            }
        }
    }


    cout << res << '\n';


    return 0;
}