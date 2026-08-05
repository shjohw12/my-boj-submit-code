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

string p1,p2,t;
vector<char> v1,v2;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>p1>>t;

    string p2 = p1;
    reverse(all(p2));

    int n = sz(t);

    int m = sz(p1);

    int lp=0, rp=n-1;

    int sw = 0;

    auto check = [&]() {
        bool ret = 1;
        if (sw==0) {
            for (int i=0, j=sz(v1)-1; i<m; i++, j--) {
                if (v1[j] != p2[i]) {
                    ret = 0;
                    break;
                }
            }
        }
        else {
            for (int i=0, j=sz(v2)-1; i<m; i++, j--) {
                if (v2[j] != p1[i]) {
                    ret = 0;
                    break;
                }
            }
        }
        return ret;
    };


    while (lp <= rp) {
        if (sw==0) {
            v1.pb(t[lp++]);
            if (sz(v1) >= m) {
                if (check()) {
                    for (int tt=m; tt; --tt) v1.pop_back();
                    sw ^= 1;
                }
            }
        }
        else {
            v2.pb(t[rp--]);
            if (sz(v2) >= m) {
                if (check()) {
                    for (int tt=m; tt; --tt) v2.pop_back();
                    sw ^= 1;
                }
            }
        }
    }

    sw = 0;
    while (sz(v2)) {
        v1.pb(v2.back()); v2.pop_back();
        if (sz(v1) >= m) {
            if (check()) {
                for (int tt=m; tt; --tt) v1.pop_back();
            }
        }
    }

    for (auto &i : v1) cout<<i;
    cout<<'\n';



    return 0;
}