#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int gcd(int x, int y) {
    return y ? gcd(y, x%y) : x;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    while (1) {
        int n; cin>>n;
        if (!n) break;
        int A[100100];
        for (int i=1; i<=n; i++) cin>>A[i];
        vector<bool> Flag(105, false);
        int res = 1;
        set<int> G;
        G.insert(A[1]);
        Flag[A[1]] = true;
        for (int i=2; i<=n; i++) {
            set<int> T;
            T.insert(A[i]);
            if (!Flag[A[i]]) {
                res++;
                Flag[A[i]] = true;
            }
            for (auto &cur : G) {
                int g = gcd(cur, A[i]);
                T.insert(g);
                if (!Flag[g]) {
                    res++;
                    Flag[g] = true;
                }
            }
            G = T;
        }
        cout << res << '\n';
    }
    return 0;
}