#include <bits/stdc++.h>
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
    int n; cin>>n;
    multiset<int, greater<int> > s;
    for (int i=1; i<=n*n; i++) {
        int a; cin>>a;
        s.insert(a);
    }
    vector<int> res;
    while (zmrl(s)) {
        int mmax = *s.begin();
        s.erase(s.begin());
        for (auto &cur : res) {
            s.erase(s.find(gcd(cur, mmax)));
            s.erase(s.find(gcd(cur, mmax)));
        }
        res.pb(mmax);
    }
    for (auto &cur : res) cout << cur << ' ';
    return 0;
}