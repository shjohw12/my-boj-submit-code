#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
void debug_out() { cerr << endl; }
template<typename Head, typename... Tail>
void debug_out(Head H, Tail... T) { cerr << " " << H, debug_out(T...); }
#define debug(...) cerr << #__VA_ARGS__ << " =", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif










signed main() {
#ifdef LOCAL
    freopen("debug", "w", stderr);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);



    int n; cin>>n;
    vector<int> v(30);
    for (int i = 1; i <= n; i++) {
        int a; cin >> a;
        for (int j = 0; j < 30; j++) {
            if (a & (1 << j)) {
                v[j]++;
            }
        }
    }

    cout << *max_element(all(v)) << '\n';










    return 0;
}