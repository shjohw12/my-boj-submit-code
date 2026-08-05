#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 1e6+5;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int le,ri; cin>>le>>ri;
    vector<int> pr;
    vector<int> mindiv(N, 0);
    for (int i=2; i<N; i+=2) mindiv[i] = 2;
    pr.pb(2);
    for (int i=3; i<N; i+=2) {
        if (mindiv[i]) continue;
        mindiv[i] = i;
        pr.pb(i);
        for (int j=i*i; j<N; j+=i*2) mindiv[j] = i;
    }
    int res = ri-le+1;
    for (auto &p : pr) {
        int pp = p*p;
        if (pp > ri) break;
        int L = (le%pp) ? (le + pp - le%pp) / pp : le/pp,
        R = (ri - ri%pp) / pp;
        if (L <= R) res -= R-L+1;
    }
    cout << res << '\n';
    return 0;
}