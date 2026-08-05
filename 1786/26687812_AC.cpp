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
const int N = 1e6;

int fail[1001001];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    char s[1001001], t[1001001];
    cin.getline(s+1, 1001001); cin.getline(t+1, 1001001);
    int n = strlen(s+1), m = strlen(t+1);
    for (int i=2, j=1; i<=m; i++) {
        while (j>1 && t[i] != t[j]) j = fail[j-1] + 1;
        if (t[i] == t[j]) fail[i] = j++;
    }
    vector<int> res;
    for (int i=1, j=1; i<=n; i++) {
        while (j>1 && s[i] != t[j]) j = fail[j-1] + 1;
        if (s[i] == t[j]) {
            if (j==m) {
                res.pb(i-m+1);
                j = fail[j] + 1;
            }
            else ++j;
        }
    }
    cout<<sz(res)<<'\n';
    for (auto &i : res) cout<<i<<' ';
    cout<<'\n';
    return 0;
}