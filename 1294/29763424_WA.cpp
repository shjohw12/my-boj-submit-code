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
    using cdq = deque<char>;

    priority_queue<cdq,vector<cdq>,greater<cdq>> pq;

    while (n--) {
        string buf; cin>>buf;
        cdq dq;
        for (auto i : buf) dq.push_back(i);
        pq.push(dq);
    }

    string res;

    while (sz(pq)) {
        auto top = pq.top(); pq.pop();
        res += top.front();
        top.pop_front();
        if (sz(top)) pq.push(top);
    }

    cout<<res<<'\n';


    return 0;
}