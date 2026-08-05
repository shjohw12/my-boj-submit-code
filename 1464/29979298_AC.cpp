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

    string s; cin>>s;
    deque<char> dq(1, s[0]);

    for (int i=1; i<sz(s); i++) {
        if (s[i] <= dq.front()) dq.push_front(s[i]);
        else dq.push_back(s[i]);
    }

    for (auto i : dq) cout<<i;

    cout<<'\n';

    return 0;
}