#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;




using ti = tuple<int, int, int>;
vector<ti> v[300300];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n; cin >> n;
    for (int i = 0; i < n; i++) {
        int t, p, b; cin >> t >> p >> b;
        v[t].push_back(ti(t - p, b, i));
    }

    priority_queue<ti, vector<ti>, greater<ti>> pq;

    int fin = -1;

    vector<int> res;

    for (int t = 0; t < 300300; t++) {
        for (auto i : v[t]) {
            pq.push(i);
        }
        if (sz(pq) && t >= fin) {
            auto [_, b, idx] = pq.top(); pq.pop();
            res.push_back(idx);
            fin = t + b;
        }
    }

    while (sz(pq)) {
        auto [_, b, idx] = pq.top(); pq.pop();
        res.push_back(idx);
    }

    for (auto i : res) {
        cout << i + 1 << ' ';
    }
    cout << '\n';






    return 0;
}