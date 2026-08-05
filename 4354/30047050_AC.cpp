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

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    string s;
    while (1) {
        cin>>s;
        if (s == ".") break;

        int n = sz(s);

        for (int i=1,j=0; i<n; i++) {
            while (j && s[i] != s[j]) j = fail[j-1];
            if (s[i] == s[j]) fail[i] = ++j;
            else fail[i] = 0;
        }

        int res = 1;

        for (int i=2; i<=n; i++) {
            if (i * fail[n-1] == n * (i-1)) {
                res = i;
            }
        }

        cout<<res<<'\n';
    }
    return 0;
}