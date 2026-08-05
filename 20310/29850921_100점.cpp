#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    string s; cin>>s;
    int cnt0 = count(all(s), '0');
    int cnt1 = count(all(s), '1');
    cnt0/=2; cnt1/=2;
    vector<bool> chk(sz(s));

    for (int i=0; i<sz(s) && cnt1; i++) {
        if (s[i] == '1') {
            chk[i] = 1;
            --cnt1;
        }
    }

    for (int i=sz(s)-1; i>=0 && cnt0; i--) {
        if (s[i] == '0') {
            chk[i] = 1;
            --cnt0;
        }
    }

    for (int i=0; i<sz(s); i++) {
        if (chk[i]) continue;
        cout<<s[i];
    }

    cout<<'\n';

    return 0;
}