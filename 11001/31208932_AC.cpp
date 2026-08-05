#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


int n, D;
int T[100100];
int V[100100];

int getres(int le, int ri, int lo, int hi) {
    if (le > ri) return 0;
    int mid = (le + ri) / 2;

    int ret = 0;
    int x = -1;

    for (int i = max(mid - D, lo); i <= min(mid, hi); i++) {
        int cur = T[mid] * (mid - i) + V[i];
        if (cur > ret) {
            ret = cur;
            x = i;
        }
    }

    assert(~x);

    ret = max(ret, getres(le, mid - 1, lo, x));
    ret = max(ret, getres(mid + 1, ri, x, hi));

    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin >> n >> D;
    for (int i = 1; i <= n; i++) cin >> T[i];
    for (int i = 1; i <= n; i++) cin >> V[i];
    cout << getres(1, n, 1, n) << '\n';

    return 0;
}