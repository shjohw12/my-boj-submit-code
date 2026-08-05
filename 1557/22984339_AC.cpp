#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 1e6+5;

vector<int> mbs;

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
    mbs.resize(N, 1);
    for (int i=2; i*i<N; i++) {
        if (mbs[i] == 1) {
            for (int j=i; j<N; j+=i) mbs[j] *= -i;
            for (int j=i*i; j<N; j+=i*i) mbs[j] = 0;
        }
    }
    for (int i=2; i<N; i++) {
        if (mbs[i] == i) mbs[i] = 1;
        else if (mbs[i] == -i) mbs[i] = -1;
        else if (mbs[i] < 0) mbs[i] = 1;
        else if (mbs[i] > 0) mbs[i] = -1;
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