#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int N = 1001001;

int fail[N];
int cache[N];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    string s,t; cin>>s>>t;

    int n = sz(s), m = sz(t);

    for (int i=1,j=0; i<m; i++) {
        while (j && t[i] != t[j]) j = fail[j-1];
        if (t[i] == t[j]) fail[i] = ++j;
        else fail[i] = 0;
    }

    string res;

    for (int i=0,j=0; i<n; i++) {
        res.push_back(s[i]);
        if (s[i] != t[j]) cache[i] = j;
        else cache[i] = 0;
        while (j && s[i] != t[j]) j = fail[j-1];
        if (s[i] == t[j]) {
            if (j == m-1) {
                int tt = m;
                while (tt--) res.pop_back();
                j = cache[i-m+1];
            }
            else {
                ++j;
            }
        }
    }

    cout<<res<<'\n';

    return 0;
}