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

    const int N = 360000;

    vector<int> s(N), t(N);
    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        s[a] = 1;
    }
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        t[a] = 1;
    }

    vector<int> fail(N);

    for (int i=1,j=0; i<N; i++) {
        while (j && t[i] != t[j]) j = fail[j-1];
        if (t[i] == t[j]) fail[i] = ++j;
        else fail[i] = 0;
    }

    s.insert(s.end(), all(s));

    for (int i=0,j=0; i<2*N-1; i++) {
        while (j && s[i] != t[j]) j = fail[j-1];
        if (s[i] == t[j]) {
            if (j == N-1) {
                cout<<"possible"<<'\n';
                return 0;
            }
            else ++j;
        }
    }

    cout<<"impossible"<<'\n';

    return 0;
}