#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<int> v(n);
    for (auto &i : v) cin>>i;

    int sum = 0, mx = -1, idx;

    for (int i=n-1, j=0; ~i; i--, j++) {
        sum += v[i];
        if (sum - j > mx) {
            idx = j;
            mx = sum - j;
        }
    }

    rotate(v.rbegin(), v.rbegin() + idx + 1, v.rend());

    int res = 0;
    queue<int> need;
    queue<int> left;
    for (int i=n-1; ~i; i--) {
        need.push(i);
        int a = v[i];
        while (a--) left.push(i);
        while (sz(need) && sz(left)) {
            int x = need.front(), y = left.front();
            res += abs(x-y)*abs(x-y);
            need.pop(); left.pop();
        }
    }

    assert(sz(need) == 0 && sz(left) == 0);

    cout<<res<<'\n';

    return 0;
}