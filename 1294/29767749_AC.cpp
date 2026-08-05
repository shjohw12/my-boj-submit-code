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

    auto cmp = [](const cdq &lhs, const cdq &rhs) {
        int i=0, j=0;
        for (; i<sz(lhs) && j<sz(rhs); i++, j++) {
            if (lhs[i] < rhs[j]) return 0;
            if (lhs[i] > rhs[j]) return 1;
        }
        if (i < sz(lhs)) {
            for (int k=0; i<sz(lhs); k++, i++) {
                if (lhs[k] < lhs[i]) return 1;
                if (lhs[k] > lhs[i]) return 0;
            }
        }
        if (j < sz(rhs)) {
            for (int k=0; j<sz(rhs); k++, j++) {
                if (rhs[k] < rhs[j]) return 0;
                if (rhs[k] > rhs[j]) return 1;
            }
        }
        return 0;
    };

    priority_queue<cdq,vector<cdq>,decltype(cmp)> pq(cmp);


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