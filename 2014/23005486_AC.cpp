#include <bits/stdc++.h>
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const long long inf = 1LL<<31;

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int k,n; cin>>k>>n;
    int prime[105];
    priority_queue<int, vector<int>, greater<int> > pq;
    for (int i=1; i<=k; i++) {
        cin>>prime[i];
        pq.push(prime[i]);
    }
    int res = 0;
    while (n--) {
        while (res == pq.top()) pq.pop();
        res = pq.top(); pq.pop();
        for (int i=1; i<=k; i++) {
            if (1LL*res*prime[i] >= inf) break;
            pq.push(res*prime[i]);
            if (res%prime[i] == 0) break;
        }
    }
    cout << res << '\n';
    return 0;
}