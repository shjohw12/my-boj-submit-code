#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
 
 
 
int A[1010][1010];
 
 
 
signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
 
 
    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> A[i][j];
        }
    }
 
    int res = 0;
 
    for (int i = 1; i <= n; i++) {
        vector<int> a;
        for (int j = 1; j <= n; j++) {
            a.push_back(A[i][j]);
        }
 
        vector<int> pf(sz(a)), sf(sz(a));
 
        pf[0] = a[0] == 1;
        for (int i = 1; i < sz(a); i++) {
            if (a[i] == 1) {
                pf[i] = pf[i - 1] + 1;
            }
            else {
                pf[i] = 0;
            }
        }
 
 
        for (int i = 0; i < sz(a); i++) {
            res = max(res, pf[i]);
        }
 
 
        sf.back() = a.back() == 1;
        for (int i = sz(a) - 2; i >= 0; i--) {
            if (a[i] == 1) {
                sf[i] = sf[i + 1] + 1;
            }
            else {
                sf[i] = 0;
            }
        }
 
 
        for (int i = 0; i < sz(a); i++) {
            if (a[i] != 2) {
                continue;
            }
            int lr = (i == 0 ? 0 : pf[i - 1]) + (i == sz(a) - 1 ? 0 : sf[i + 1]);
            res = max(res, lr + 1);
        }
    }
 
    for (int j = 1; j <= n; j++) {
        vector<int> a;
        for (int i = 1; i <= n; i++) {
            a.push_back(A[i][j]);
        }
 
        vector<int> pf(sz(a)), sf(sz(a));
 
        pf[0] = a[0] == 1;
        for (int i = 1; i < sz(a); i++) {
            if (a[i] == 1) {
                pf[i] = pf[i - 1] + 1;
            }
            else {
                pf[i] = 0;
            }
        }
 
 
        for (int i = 0; i < sz(a); i++) {
            res = max(res, pf[i]);
        }
 
 
        sf.back() = a.back() == 1;
        for (int i = sz(a) - 2; i >= 0; i--) {
            if (a[i] == 1) {
                sf[i] = sf[i + 1] + 1;
            }
            else {
                sf[i] = 0;
            }
        }
 
 
        for (int i = 0; i < sz(a); i++) {
            if (a[i] != 2) {
                continue;
            }
            int lr = (i == 0 ? 0 : pf[i - 1]) + (i == sz(a) - 1 ? 0 : sf[i + 1]);
            res = max(res, lr + 1);
        }
    }
 
 
    for (int k = n; k >= 1; k--) {
        vector<int> a;
        for (int i = 1, j = k; i >= 1 && i <= n && j >= 1 && j <= n; i++, j++) {
            a.push_back(A[i][j]);
        }
 
        vector<int> pf(sz(a)), sf(sz(a));
 
        pf[0] = a[0] == 1;
        for (int i = 1; i < sz(a); i++) {
            if (a[i] == 1) {
                pf[i] = pf[i - 1] + 1;
            }
            else {
                pf[i] = 0;
            }
        }
 
 
        for (int i = 0; i < sz(a); i++) {
            res = max(res, pf[i]);
        }
 
 
        sf.back() = a.back() == 1;
        for (int i = sz(a) - 2; i >= 0; i--) {
            if (a[i] == 1) {
                sf[i] = sf[i + 1] + 1;
            }
            else {
                sf[i] = 0;
            }
        }
 
 
        for (int i = 0; i < sz(a); i++) {
            if (a[i] != 2) {
                continue;
            }
            int lr = (i == 0 ? 0 : pf[i - 1]) + (i == sz(a) - 1 ? 0 : sf[i + 1]);
            res = max(res, lr + 1);
        }
    }
 
    for (int k = 1; k <= n; k++) {
        vector<int> a;
        for (int i = k, j = 1; i >= 1 && i <= n && j >= 1 && j <= n; i++, j++) {
            a.push_back(A[i][j]);
        }
 
        vector<int> pf(sz(a)), sf(sz(a));
 
        pf[0] = a[0] == 1;
        for (int i = 1; i < sz(a); i++) {
            if (a[i] == 1) {
                pf[i] = pf[i - 1] + 1;
            }
            else {
                pf[i] = 0;
            }
        }
 
 
        for (int i = 0; i < sz(a); i++) {
            res = max(res, pf[i]);
        }
 
 
        sf.back() = a.back() == 1;
        for (int i = sz(a) - 2; i >= 0; i--) {
            if (a[i] == 1) {
                sf[i] = sf[i + 1] + 1;
            }
            else {
                sf[i] = 0;
            }
        }
 
 
        for (int i = 0; i < sz(a); i++) {
            if (a[i] != 2) {
                continue;
            }
            int lr = (i == 0 ? 0 : pf[i - 1]) + (i == sz(a) - 1 ? 0 : sf[i + 1]);
            res = max(res, lr + 1);
        }
    }
 
    for (int k = 1; k <= n; k++) {
        vector<int> a;
        for (int i = k, j = 1; i >= 1 && i <= n && j >= 1 && j <= n; i--, j++) {
            a.push_back(A[i][j]);
        }
 
        vector<int> pf(sz(a)), sf(sz(a));
 
        pf[0] = a[0] == 1;
        for (int i = 1; i < sz(a); i++) {
            if (a[i] == 1) {
                pf[i] = pf[i - 1] + 1;
            }
            else {
                pf[i] = 0;
            }
        }
 
 
        for (int i = 0; i < sz(a); i++) {
            res = max(res, pf[i]);
        }
 
 
        sf.back() = a.back() == 1;
        for (int i = sz(a) - 2; i >= 0; i--) {
            if (a[i] == 1) {
                sf[i] = sf[i + 1] + 1;
            }
            else {
                sf[i] = 0;
            }
        }
 
 
        for (int i = 0; i < sz(a); i++) {
            if (a[i] != 2) {
                continue;
            }
            int lr = (i == 0 ? 0 : pf[i - 1]) + (i == sz(a) - 1 ? 0 : sf[i + 1]);
            res = max(res, lr + 1);
        }
    }
 
    for (int k = 1; k <= n; k++) {
        vector<int> a;
        for (int i = n, j = k; i >= 1 && i <= n && j >= 1 && j <= n; i--, j++) {
            a.push_back(A[i][j]);
        }
 
        vector<int> pf(sz(a)), sf(sz(a));
 
        pf[0] = a[0] == 1;
        for (int i = 1; i < sz(a); i++) {
            if (a[i] == 1) {
                pf[i] = pf[i - 1] + 1;
            }
            else {
                pf[i] = 0;
            }
        }
 
 
        for (int i = 0; i < sz(a); i++) {
            res = max(res, pf[i]);
        }
 
 
        sf.back() = a.back() == 1;
        for (int i = sz(a) - 2; i >= 0; i--) {
            if (a[i] == 1) {
                sf[i] = sf[i + 1] + 1;
            }
            else {
                sf[i] = 0;
            }
        }
 
 
        for (int i = 0; i < sz(a); i++) {
            if (a[i] != 2) {
                continue;
            }
            int lr = (i == 0 ? 0 : pf[i - 1]) + (i == sz(a) - 1 ? 0 : sf[i + 1]);
            res = max(res, lr + 1);
        }
    }
 
 
    cout << res << '\n';
 
 
 
 
    return 0;
}
