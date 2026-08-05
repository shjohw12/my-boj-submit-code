#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
using ti = tuple<int,int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int n,m;
ti A[30];
int B[15];
vector<ti> choice;
int root[15];
vector<pi> res;
int resw = inf;


int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

void dfs(int idx, int cnt) {
    if (cnt==0) {
        for (int i=1; i<=n; i++) root[i] = i;
        int tmp = 0;
        bool yes = true;
        vector<int> Cnt(n+5, 0);
        for (auto &[a,b,weight] : choice) {
            int fa = Find(a), fb = Find(b);
            if (fa == fb) {
                yes = false;
                break;
            }
            root[fa] = fb;
            ++Cnt[a]; ++Cnt[b];
            tmp += weight;
        }
        if (yes) {
            for (int i=1; i<=n; i++) {
                if (Cnt[i]==0 || Cnt[i] > B[i]) {
                    yes = false;
                    break;
                }
            }
        }
        if (yes) {
            if (tmp < resw) {
                resw = tmp;
                res.clear();
                for (auto &[a,b,_] : choice) {
                    res.pb(mp(a,b));
                }
            }
        }
        return;
    }
    for (int i=idx; i<=m; i++) {
        choice.pb(A[i]);
        dfs(i+1, cnt-1);
        choice.pop_back();
    }
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n>>m;
    if (n==1) {
        cout<<"YES"<<'\n';
        return 0;
    }
    for (int i=1; i<=n; i++) {
        cin>>B[i];
        if (B[i]==0) {
            cout<<"NO"<<'\n';
            return 0;
        }
    }
    for (int i=1; i<=m; i++) {
        int a,b,c; cin>>a>>b>>c;
        A[i] = mt(a,b,c);
    }
    dfs(1, n-1);
    if (resw == inf) {
        cout<<"NO"<<'\n';
    }
    else {
        cout<<"YES"<<'\n';
        for (auto &[a,b] : res) cout<<a<<' '<<b<<'\n';
    }
    return 0;
}