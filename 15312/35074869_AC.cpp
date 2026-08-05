#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



const int cnt[] = { 3, 2, 1, 2, 3, 3, 2, 3, 3, 2, 2, 1, 2, 2, 1, 2, 2, 2, 1, 2, 1, 1, 1, 2, 2, 1 };



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    string s, t; cin >> s >> t;

    vector<int> v;

    for (int i = 0, j = 0, sw = 0; i < sz(s) || j < sz(t); sw ^= 1) {
        if (sw == 0) {
            v.push_back(cnt[s[i] - 'A']);
            ++i;
        }
        else {
            v.push_back(cnt[t[j] - 'A']);
            ++j;
        }
    }

    while (sz(v) > 2) {
        vector<int> v_nxt;
        for (int i = 1; i < sz(v); i++) {
            v_nxt.push_back((v[i] + v[i - 1]) % 10);
        }
        swap(v, v_nxt);
    }



    cout << v[0] << v[1] << '\n';



    return 0;
}