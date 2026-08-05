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


    int n, K; cin >> n >> K;
    list<pi> li;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < K; j++) {
            int a; cin >> a;
            li.push_back(pi(a, i));
        }
    }

    int cur = 0;

    while (sz(li) > 1) {
        auto it = li.begin();
        advance(it, cur);
        int a = it->first;
        li.erase(it);
        cur = (cur + a - 1) % sz(li);
    }


    cout << li.begin()->second << ' ' << li.begin()->first << '\n';



    return 0;
}