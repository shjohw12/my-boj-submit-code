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
    string s; cin>>s;

    int cnt = 1;
    for (int i=1; i<n; i++) {
        if (s[i] != s[i-1]) ++cnt;
    }

    cout<<(cnt+2) / 2<<'\n';



    return 0;
}