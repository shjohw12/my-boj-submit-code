#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int res = 0;

void f(string s) {
    ++res;
    int n = sz(s);
    if (n%2 == 0) return;
    if (s.substr(0, n/2) == s.substr(n/2+1)) {
        f(s.substr(0, n/2+1));
        f(s.substr(n/2));
    }
    if (s.substr(0, n/2) == s.substr(n/2, n/2)) {
        f(s.substr(n/2));
    }
    if (s.substr(1, n/2) == s.substr(n/2+1)) {
        f(s.substr(0, n/2+1));
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    string s; cin>>s;
    f(s);
    --res;
    cout<<res<<'\n';

    return 0;
}