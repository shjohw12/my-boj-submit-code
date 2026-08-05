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

    int n; cin>>n;
    vector<int> s(n), t(n);
    for (auto &i : s) cin>>i;
    for (auto &i : t) cin>>i;

    for (int i=1; i<n; i++) {
        s[i] -= s[0];
        if (s[i] < 0) s[i] += 360000;
        t[i] -= t[0];
        if (t[i] < 0) t[i] += 360000;
    }

    s[0] = t[0] = 0;

    s.insert(s.end(), all(s));

    vector<int> fail(n);

    for (int i=1,j=0; i<n; i++) {
        while (j && t[i] != t[j]) j = fail[j-1];
        if (t[i] == t[j]) fail[i] = ++j;
        else fail[i] = 0;
    }

    auto f = [](int x) {
        return (x + 360000) % 360000;
    };

    for (int i=0,j=0; i<2*n-1; i++) {
        // printf("%lld %lld %lld\n", i, j, s[i-j]);
        while (j && f(s[i] - s[i-j]) != t[j]) j = fail[j-1];
        if (f(s[i] - s[i-j]) == t[j]) {
            if (j == n-1) {
                cout<<"possible"<<'\n';
                return 0;
            }
            else ++j;
        }
    }

    cout<<"impossible"<<'\n';

    return 0;
}