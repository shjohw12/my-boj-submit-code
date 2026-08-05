#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

char S[2020];
char T[2020];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int TC; cin>>TC;
    int K,L; cin>>K>>L;
    int n,m;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n>>(S+1)>>m>>(T+1);
        if (K == 1 && count(S+1, S+n+1, '0') == n && count(T+1, T+m+1, '0') == m) {
            cout<<"YS"<<'\n';
            continue;
        }
        if (n == m) cout<<"YS"<<'\n';
        else if (n > m) cout<<"S"<<'\n';
        else cout<<"Y"<<'\n';
    }
    return 0;
}