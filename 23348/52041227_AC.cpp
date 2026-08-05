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
 
 
 
    int A, B, C; cin >> A >> B >> C;
 
    int n; cin >> n;
    int res = 0;
    for (int i = 0; i < n; i++) {
        int cur = 0;
        for (int j = 0; j < 3; j++) {
            int a, b, c; cin >> a >> b >> c;
            cur += A * a + B * b + C * c;
        }
        res = max(res, cur);
    }
 
    cout << res << '\n';
 
 
 
 
 
 
    return 0;
}
