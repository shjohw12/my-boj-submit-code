#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
using ti = tuple<int,int,int>;

int tree[50050<<1];

int sumq(int le, int ri) {
    int ret = 0;
    for (le+=50001, ri+=50001; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret += tree[le++];
        if (~ri&1) ret += tree[ri--];
    }
    return ret;
}

void update(int idx) {
    for (idx+=50001; idx; idx>>=1) tree[idx]++;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin>>n;
    vector<ti> v(n);
    for (auto &[a,b,c] : v) cin>>b>>a>>c;
    sort(all(v));
    set<int,greater<int> > se;
    for (int i=0; i<=50000; i++) se.insert(i);

    int res = 0;
    for (auto [a,b,c] : v) {
        swap(a,b);
        int x = c - sumq(a,b);
        while (x > 0) {
            auto it = se.lower_bound(b);
            update(*it);
            ++res;
            se.erase(it);
            --x;
        }
    }
    cout<<res<<'\n';


    return 0;
}