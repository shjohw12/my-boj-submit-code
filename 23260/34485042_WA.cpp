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

void init() {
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




signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    init();


    vector<bool> chk(MAXN + 5);
    vector<int> mindiv(MAXN + 5);

    for (int i = 2; i < MAXN; i += 2) {
        mindiv[i] = 2;
    }

    for (int i = 3; i < MAXN; i += 2) {
        if (chk[i]) {
            continue;
        }
        mindiv[i] = i;
        if (ll(i) * i >= MAXN) {
            continue;
        }
        for (int j = i * i; j < MAXN; j += i * 2) {
            if (mindiv[j] == 0) {
                mindiv[j] = i;
            }
        }
    }


    int n, K; cin >> n >> K;

    vector<int> a(n);
    for (auto &i : a) {
        cin >> i;
    }

    int res = comb(n, K);

    unordered_map<int, int> ma;

    for (int i = 0; i < n; i++) {
        int x = a[i];
        while (x > 1) {
            int d = mindiv[x];
            while (x % d == 0) {
                x /= d;
            }
            ++ma[d];
        }
    }

    for (auto [_, cnt] : ma) {
        res -= comb(cnt, K);
        if (res < 0) {
            res += mod;
        }
    }


    cout << res << '\n';




    return 0;
}