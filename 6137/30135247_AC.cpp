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

    int n; string s,t; cin>>n;
    while (n--) {
        char c; cin>>c; s.push_back(c);
    }

    for (int i=0,j=sz(s)-1; i<=j;) {
        if (s[i] == s[j]) {
            int ii=i, jj=j;
            while (ii <= jj && s[ii] == s[jj] && s[ii] <= s[i]) {
                ii++, jj--;
            }
            if (ii < jj && s[ii] < s[jj]) {
                t.push_back(s[i++]);
            }
            else {
                t.push_back(s[j--]);
            }
        }
        else if (s[i] < s[j]) {
            t.push_back(s[i++]);
        }
        else {
            t.push_back(s[j--]);
        }
    }

    for (int i=0; i<sz(t); i+=80) {
        for (int j=i; j<min(sz(t), i+80); j++) cout<<t[j];
        cout<<'\n';
    }


    return 0;
}