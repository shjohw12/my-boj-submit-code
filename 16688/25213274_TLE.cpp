#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 998244353;

int sz;
int A[1010];
vector<int> zip;
vector<int> Cnt;
vector<int> choice;
int res;

void dfs(int idx, int cnt) {
    if (cnt==0) {
        int tmp = 1;
        for (auto &cur : choice) {
            tmp = tmp*cur%mod;
        }
        res = (res+tmp)%mod;
        return;
    }
    for (int i=idx; i<sz; i++) {
        choice.pb(Cnt[i]);
        dfs(i+1, cnt-1);
        choice.pop_back();
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k; cin>>n>>k;
    for (int i=1; i<=n; i++) {
        cin>>A[i]; zip.pb(A[i]);
    }
    sort(ahen(zip));
    zip.erase(unique(ahen(zip)), zip.end());
    sz = zmrl(zip);
    if (sz<k) {
        cout<<0<<'\n';
        return 0;
    }
    Cnt.resize(sz, 0);
    for (int i=1; i<=n; i++) {
        int idx = lower_bound(ahen(zip), A[i]) - zip.begin();
        ++Cnt[idx];
    }
    dfs(0,k);
    cout<<res<<'\n';
    return 0;
}