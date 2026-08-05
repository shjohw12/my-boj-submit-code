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
    ios::sync_with_stdio(0);
    cin.tie(0);



    int n; cin >> n;
    map<int,int> ma;
    for (int i=0; i<n; i++) {
        int a, c;
        char b;

        cin >> a >> b >> c;
        if (b == 'L') {
            c = -c;
        }

        ma[a] = c;
    }

    int x; cin >> x;
    while (1) {
        auto it = ma.find(x);
        if (it == ma.end()) {
            break;
        }
        x += it->second;
    }

    cout << x << '\n';








    return 0;
}