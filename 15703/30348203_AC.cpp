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
    vector<int> v(n);
    for (auto &i : v) cin>>i;

    sort(all(v), greater<int>());

    int here = -1;
    for (int le=1,ri=n; le<=ri;) {
        int mid = (le+ri) / 2;
        priority_queue<int> pq;
        for (int i=1; i<=mid; i++) {
            pq.push(inf);
        }
        bool ok = 1;
        for (int i=0; i<n; i++) {
            if (pq.top() == 0) {
                ok = 0;
                break;
            }
            int x = pq.top(); pq.pop();
            pq.push(min(x-1, v[i]));
        }

        if (ok) {
            here = mid;
            ri = mid - 1;
        }
        else {
            le = mid + 1;
        }
    }

    assert(~here);

    cout<<here<<'\n';

    return 0;
}