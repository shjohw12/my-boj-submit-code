#include<bits/stdc++.h>
#define int long long
#define double long double
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const double eps = 1.0e-14;

double tree[500500<<2];

void update(int node, int st, int en, int idx, double val) {
    if (st==en) {
        tree[node] = val;
        return;
    }
    if (idx <= st+en>>1) update(node<<1, st, st+en>>1, idx, val);
    else update(node<<1|1, (st+en>>1)+1, en, idx, val);
    tree[node] = tree[node<<1]*(1-tree[node<<1|1]) + tree[node<<1|1]*(1-tree[node<<1]);
}

double solve(int node, int st, int en, int le, int ri) {
    if (en < le || st > ri || le > ri) return 0;
    if (le <= st && en <= ri) return tree[node];
    double L = solve(node<<1, st, st+en>>1, le, ri);
    double R = solve(node<<1|1, (st+en>>1)+1, en, le, ri);
    return L*(1-R) + R*(1-L);
}

void prt(double x) {
    if (abs(x-0.5) < eps) cout<<"SAME";
    else if (x>0.5) cout<<"ALIVE";
    else cout<<"DEAD";
    cout<<'\n';
}

double A[500500];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    int cnt = 0;
    for (int i=1; i<=n; i++) {
        double a; cin>>a;
        A[i]=a;
        if (a==0.5) cnt++;
        update(1, 1, n, i, a);
    }
    if (cnt) {
        assert(abs(tree[1]-0.5) < eps);
    }
    else {
        assert(abs(tree[1]-0.5) >= eps);
    }
    prt(solve(1, 1, n, 1, n));
    while (m--) {
        int idx; double a; cin>>idx>>a;
        if (A[idx]==0.5 && a!=0.5) --cnt;
        else if (A[idx]!=0.5 && a==0.5) ++cnt;
        A[idx]=a;
        update(1, 1, n, idx, a);
        if (cnt) {
            assert(abs(tree[1]-0.5) < eps);
        }
        else {
            assert(abs(tree[1]-0.5) >= eps);
        }
        prt(solve(1, 1, n, 1, n));
    }
    return 0;
}