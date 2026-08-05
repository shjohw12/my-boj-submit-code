#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using ll = __int128_t;
const int inf = 1e18;

vector<pii> P;
int sz;
int a,b,x;
int resl = inf;
map<int, int> M;

void dfs(int idx, int val) {
    if (idx == sz) {
        int na = (a+val-1)/val*val;
        if (na == a) return;
        ll one = 1;
        if (one*na*(na+x)/val <= resl) {
            resl = one*na*(na+x)/val;
            auto it = M.find(resl);
            if (it == M.end()) M[resl] = na-a;
            else it->se = min(it->se, na-a);
        }
        return;
    }
    dfs(idx+1, val);
    int mul = 1;
    for (int i=1; i<=P[idx].se; i++) {
        mul *= P[idx].fi;
        dfs(idx+1, val*mul);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>a>>b;
    if (a>b) swap(a,b);
    x = b-a;
    if (!x) {
        cout<<a<<'\n';
        return 0;
    }
    if (x==1) {
        cout<<a*b<<'\n';
        return 0;
    }
    int xx = x;
    for (int i=2; i*i<=xx; i++) {
        if (xx%i) continue;
        int cnt = 0;
        while (xx%i == 0) {
            xx/=i;
            cnt++;
        }
        P.pb({i, cnt});
    }
    if (xx>1) P.pb({xx, 1});
    sz = zmrl(P);
    dfs(0, 1);
    cout << max(1LL, M[resl]) << '\n';
    return 0;
}