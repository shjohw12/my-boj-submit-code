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

string s,t;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>s>>t;
    int n = sz(s), m = sz(t);

    int lp=0, rp=m-n;
    vector<char> v1;
    vector<char> v2;
    int sw = 0;
    while (lp<=rp) {

        if (sw==0) {
            bool chk = 1;
            for (int i=lp, j=0; i<lp+n; i++, j++) {
                if (s[j] != t[i]) {
                    chk = 0;
                    break;
                }
            }
            if (chk) {
                lp += n;
                sw ^= 1;
            }
            else {
                v1.pb(t[lp++]);
            }
        }
        else {
            bool chk = 1;
            for (int i=rp, j=0; i<rp+n; i++, j++) {
                if (s[j] != t[i]) {
                    chk = 0;
                    break;
                }
            }
            if (chk) {
                rp -= n;
                sw ^= 1;
            }
            else {
                v2.pb(t[rp+n-1]);
                --rp;
            }
        }
    }

    for (int i=lp; i<rp+n; i++) v1.pb(t[i]);

    reverse(all(v2));


    for (auto &i : v1) cout<<i;
    for (auto &i : v2) cout<<i;
    cout<<'\n';

    return 0;
}