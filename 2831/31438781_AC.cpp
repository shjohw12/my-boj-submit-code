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


    int n; cin >> n;
    vector<int> m1, m2;
    vector<int> w1, w2;

    for (int i = 1; i <= n; i++) {
        int a; cin >> a;
        if (a > 0) m1.push_back(a);
        else m2.push_back(-a);
    }

    for (int i = 1; i <= n; i++) {
        int a; cin >> a;
        if (a > 0) w2.push_back(a);
        else w1.push_back(-a);
    }

    sort(all(m1));
    sort(all(w1));

    int res = 0;

    for (int i = 0, j = 0; i < sz(m1) && j < sz(w1); i++) {
        while (j < sz(w1) && m1[i] >= w1[j]) ++j;
        if (j < sz(w1)) {
            ++res;
            ++j;
        }
        else break;
    }

    sort(all(m2), greater<int>());
    sort(all(w2), greater<int>());

    for (int i = 0, j = 0; i < sz(m2) && j < sz(w2); i++) {
        while (j < sz(w2) && m2[i] <= w2[j]) ++j;
        if (j < sz(w2)) {
            ++res;
            ++j;
        }
        else break;
    }

    cout << res << '\n';

    return 0;
}