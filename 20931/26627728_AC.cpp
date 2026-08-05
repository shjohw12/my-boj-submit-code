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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

// 2^i 번째 조상
int par[20][150150];
// 2^i 번째 조상에 도달하기 위한 가중치
int weight[20][150150];

inline int lg2(int x) {
    return 31 - __builtin_clz(x);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int q; cin>>q;
    int m = 1;
    int res = 0;
    for (int i=1; i<=q; i++) {
        string t; int x,L; cin>>t>>x>>L;
        if (t[0]=='q') {
            int le=1, ri=i;
            res = x;
            while (le<=ri) {
                int mid = le+ri>>1;
                int a = mid;
                int need = 0;
                int ppar = x;
                while (a && need <= L) {
                    int lg = lg2(a);
                    need += weight[lg][ppar];
                    ppar = par[lg][ppar];
                    a -= 1<<lg;
                }
                if (need <= L) {
                    res=ppar;
                    le=mid+1;
                }
                else {
                    ri=mid-1;
                }
            }
            cout<<res<<'\n';
        }
        else {
            x=(x+res)%m;
            par[0][m] = x;
            weight[0][m] = L;
            for (int i=1; i<20; i++) {
                int a = (1<<i)-1;
                int p = x;
                int w = L;
                while (a) {
                    int lg = lg2(a);
                    w += weight[lg][p];
                    p = par[lg][p];
                    a -= 1<<lg;
                }
                par[i][m] = p;
                weight[i][m] = w;
            }
            ++m;
        }
    }
    return 0;
}