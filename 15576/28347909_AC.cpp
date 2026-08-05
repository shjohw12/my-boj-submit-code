#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const double tau = 2*acos(-1);
using base = complex<double>;

inline int lg(int x) {
    return 31 - __builtin_clz(x);
}


void fft(vector<base> &v, bool inv) {
    int n = sz(v);

    for (int i=1, j=0; i<n-1; i++) {
        for (int bit=n>>1; !((j ^= bit) & bit); bit>>=1);
        if (i < j) swap(v[i], v[j]);
    }

    for (int len=2; len<=n; len<<=1) {
        double x = (inv ? tau : -tau) / len;
        base wlen(cos(x), sin(x));
        for (int i=0; i<n; i+=len) {
            base w(1);
            for (int j=0; j<len>>1; j++) {
                base even = v[i|j], odd = v[i|j|(len>>1)]*w;
                v[i|j] = even + odd;
                v[i|j|(len>>1)] = even - odd;
                w *= wlen;
            }
        }
    }

    if (inv) {
        for (int i=0; i<n; i++) v[i] /= n;
    }
}

void multiply(vector<int> &a, vector<int> &b, vector<int> &res) {
    vector<base> fa(all(a)), fb(all(b));

    int n = max(sz(a), sz(b));
    n = 1<<(1 + lg(n) + (__builtin_popcount(n) != 1));

    fa.resize(n);
    fb.resize(n);

    fft(fa, 0); fft(fb, 0);

    for (int i=0; i<n; i++) {
        fa[i] *= fb[i];
    }

    fft(fa, 1);
    res.resize(n);
    for (int i=0; i<n; i++) {
        res[i] = int(round(fa[i].real()));
    }
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    string s,t; cin>>s>>t;
    vector<int> a(sz(s)), b(sz(t));
    for (int i=0; i<sz(s); i++) {
        a[i] = s[i] - '0';
    }
    for (int i=0; i<sz(t); i++) {
        b[i] = t[i] - '0';
    }
    reverse(all(a)), reverse(all(b));
    vector<int> res;
    multiply(a, b, res);
    while (sz(res) && res.back() == 0) res.pop_back();

    for (int i=0; i<sz(res)-1; i++) {
        if (res[i] >= 10) {
            res[i+1] += (res[i] / 10);
            res[i] %= 10;
        }
    }

    reverse(all(res));
    if (sz(res) == 0) res.pb(0);
    for (auto &i : res) cout<<i;
    cout<<'\n';

    return 0;
}