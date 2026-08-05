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

    int TC; cin>>TC;
    int n;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n;
        deque<char> dq(1); cin>>dq[0];
        for (int i=1; i<n; i++) {
            char c; cin>>c;
            if (c <= dq.front()) dq.push_front(c);
            else dq.push_back(c);
        }
        for (auto i : dq) cout<<i;
        cout<<'\n';
    }
    return 0;
}