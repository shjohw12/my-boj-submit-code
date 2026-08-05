#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int pw2[20], pw11[20];
bool flag;
vector<int> res;

void dfs(int idx, int n, int lead) {
    if (flag || n<0) return;
    if (idx<0) {
        if (!n) flag = true;
        return;
    }
    int mmax = 0;
    for (int i=0; i<=idx; i++) {
        mmax += pw11[i]*pw2[lead+idx-i];
    }
    mmax *= 9;
    if (mmax < n) return;
    res.pb(0);
    dfs(idx-1, n, lead ? lead+1 : 0);
    if (flag) return;
    res.pop_back();
    for (int i=1; i<=9; i++) {
        res.pb(i);
        dfs(idx-1, n-i*pw11[idx]*pw2[lead], lead+1);
        if (flag) return;
        res.pop_back();
    }
}


signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    pw2[0] = pw11[0] = 1;
    for (int i=1; i<=17; i++) {
        pw2[i] = pw2[i-1]*2;
        pw11[i] = pw11[i-1]*11;
    }
    dfs(17, n, 0);
    if (!flag) {
        cout << "NIE\n";
        return 0;
    }
    int base = 1;
    reverse(ahen(res));
    int ans = 0;
    for (auto &cur : res) {
        ans += cur*base;
        base*=10;
    }
    cout << ans << '\n';
    return 0;
}