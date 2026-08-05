#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 1e5+5;

vector<int> mbs(N, 1);
int mindiv[N];
vector<int> v;
int p;

int f(int x) {
    int ret = 0;
    for (auto &cur : v) {
        if (cur >= p || cur*p > x) break;
        ret += -mbs[cur*p]*(x/(cur*p));
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n>>p;
    if (p > N) {
        cout << (n == 1 ? p : 0) << '\n';
        return 0;
    }
    for (int i=2; i<N; i+=2) mindiv[i] = 2;
    v.pb(1);
    v.pb(2);
    for (int i=3; i<N; i+=2) {
        if (mindiv[i]) continue;
        mindiv[i] = i;
        v.pb(i);
        for (int j=i*i; j<N; j+=i*2) {
            if (!mindiv[j]) mindiv[j] = i;
        }
    }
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
    int le = p*n, ri = 1e9, res = 0;
    while (le <= ri) {
        int mid = (le+ri)/2;
        if (f(mid) < n) le=mid+1;
        else {
            ri=mid-1;
            res=mid;
        }
    }
    cout << res << '\n';
    return 0;
}