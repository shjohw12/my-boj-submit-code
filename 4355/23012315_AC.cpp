#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

vector<int> prime, cand;
int n, r, res;

void dfs(int idx, int cnt) {
    if (cnt == r) {
        int m = 1;
        for (auto &cur : cand) m *= cur;
        if (r&1) res -= (n-1)/m;
        else res += (n-1)/m;
        return;
    }
    for (int i=idx; i<zmrl(prime); i++) {
        cand.pb(prime[i]);
        dfs(i+1, cnt+1);
        cand.pop_back();
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    while (1) {
        cin>>n;
        if (!n) break;
        int nn = n;
        res = n-1;
        prime.clear();
        for (int i=2; i*i<=nn; i++) {
            if (nn % i) continue;
            while (nn % i == 0) {
                nn /= i;
            }
            prime.pb(i);
        }
        if (nn > 1) prime.pb(nn);
        for (r=1; r<=zmrl(prime); r++) dfs(0, 0);
        cout << res << '\n';
    }
    return 0;
}