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

    int n,k; string s; cin>>n>>k>>s;

    priority_queue<pi,vector<pi>,greater<pi>> pq;

    for (int i=0; i<n; i++) {
        while (sz(pq) && k && pq.top().first < (s[i] - '0')) {
            pq.pop(); --k;
        }
        pq.push(pi(s[i] - '0', i));
    }

    vector<int> res(sz(s), -1);

    while (sz(pq)) {
        res[pq.top().second] = pq.top().first;
        pq.pop();
    }

    for (int i=n-1; i>=0&&k; i--) {
        if (res[i] != -1) {
            res[i] = -1;
            --k;
        }
    }

    for (int i=0; i<n; i++) {
        if (res[i] == -1) continue;
        cout<<res[i];
    }

    cout<<'\n';


    return 0;
}