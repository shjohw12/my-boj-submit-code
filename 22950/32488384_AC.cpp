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


    int n; string s; cin >> n >> s;
    int K; cin >> K;
    reverse(all(s));
    while (sz(s) < K) s.push_back('0');

    cout << (count(s.begin(), s.begin() + K, '0') == K ? "YES" : "NO") << '\n';


    return 0;
}