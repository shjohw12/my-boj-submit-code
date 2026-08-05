#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;







signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int TC; cin >> TC;
    while (TC--) {
        int n, K; cin >> n >> K;
        multiset<int> s;
        for (int i = 1; i <= n; i++) {
            int a; cin >> a;
            s.insert(a);
        }

        int res = 0;
        priority_queue<int> pq;

        while (sz(s)) {
            while (K < *s.begin() && sz(pq)) {
                K += 2 * pq.top(); pq.pop();
                ++res;
            }

            if (K < *s.begin()) {
                res = -1;
                break;
            }

            auto it = prev(s.upper_bound(K));

            K -= *it;
            pq.push(*it);
            s.erase(it);
        }



        cout << res << '\n';
    }






    return 0;
}