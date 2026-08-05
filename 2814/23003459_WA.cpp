#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1e9;

bool check[100100];
vector<int> prime, small, cand;
int p,r,mid,tmp;

void dfs(int idx, int cnt) {
    if (cnt == r) {
        int m = 1;
        for (auto &cur : cand) {
            m*=cur;
            if (m*p > mid) return;
        }
        if (r&1) tmp -= mid/(m*p);
        else tmp += mid/(m*p);
        return;
    }
    for (int i=idx; i<zmrl(small); i++) {
        cand.pb(small[i]);
        dfs(i+1, cnt+1);
        cand.pop_back();
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n>>p;
    if (n==1) {
        cout << p << '\n';
        return 0;
    }
    if (p*p > inf) {
        cout << 0 << '\n';
        return 0;
    }
    for (int i=2; i*i<=inf; i+=2) check[i] = true;
    prime.pb(2);
    for (int i=3; i*i<=inf; i+=2) {
        if (check[i]) continue;
        check[i] = true;
        prime.pb(i);
        for (int j=i*i; j*j<=inf; j+=i*2) check[j] = true;
    }
    if (p > 50) {
        int lim = inf / p;
        vector<bool> flag(20202020, false);
        for (auto &cur : prime) {
            if (cur >= p) break;
            for (int i=cur; i<=lim; i+=cur) flag[i] = true;
        }
        int cnt = 0;
        int i;
        for (i=1; i<=lim && cnt<n; i++) {
            if (!flag[i]) cnt++;
        }
        if (cnt == n) cout << i*p << '\n';
        else cout << 0 << '\n';
        return 0;
    }
    for (auto &cur : prime) {
        if (cur >= p) break;
        small.pb(cur);
    }
    int le = n*p, ri = inf, res = 0;
    while (le <= ri) {
        mid = (le+ri)/2;
        tmp = mid/p;
        for (r=1; r<=zmrl(small); r++) {
            dfs(0, 0);
        }
        if (tmp < n) le = mid+1;
        else {
            ri = mid-1;
            res = mid;
        }
    }
    cout << res << '\n';
    return 0;
}