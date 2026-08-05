#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 1e6;

int mbs[N+5];

int f(int x) {
    int ret = 0;
    for (int i=1; i*i<=x; i++) {
        ret += (mbs[i]*(x/(i*i)));
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int k; cin>>k;
    mbs[1] = 1;
    for (int i=1; i<N; i++) {
        for (int j=i<<1; j<N; j+=i) mbs[j] -= mbs[i];
    }
    int le = 1, ri = 1e12, res;
    while (le <= ri) {
        int mid=(le+ri)/2;
        int cnt = f(mid);
        if (cnt < k) le=mid+1;
        else {
            ri=mid-1;
            res=mid;
        }
    }
    cout << res << '\n';
    return 0;
}