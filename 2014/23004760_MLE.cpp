#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int k,n; cin>>k>>n;
    int prime[105];
    priority_queue<int, vector<int>, greater<int> > pq1;
    priority_queue<int> pq2;
    for (int i=1; i<=k; i++) {
        cin>>prime[i];
        pq1.push(prime[i]);
    }
    while (n--) {
        while (zmrl(pq2) && pq1.top() == pq2.top()) pq1.pop();
        int cur = pq1.top();
        pq2.push(cur);
        for (int i=1; i<=k; i++) {
            pq1.push(cur*prime[i]);
        }
    }
    cout << pq2.top() << '\n';
    return 0;
}