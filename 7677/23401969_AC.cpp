#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int mod = 10000;

struct mat {
    int a11, a12, a21, a22;
};

mat operator*(mat &m1, mat &m2) {
    return {(m1.a11*m2.a11 + m1.a12*m2.a21)%mod, (m1.a11*m2.a12 + m1.a12*m2.a22)%mod, (m1.a21*m2.a11 + m1.a22*m2.a21)%mod, (m1.a21*m2.a12 + m1.a22*m2.a22)%mod};
};

mat f(mat cur, int n) {
    if (n==1) return cur;
    mat tmp = f(cur, n/2);
    tmp = tmp*tmp;
    if (~n&1) return tmp;
    return tmp*cur;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    while (1) {
        int n; cin>>n;
        if (n<0) break;
        if (!n) {
            cout<<n<<'\n';
            continue;
        }
        mat ret = f({1,1,1,0}, n);
        cout << ret.a12 << '\n';
    }
    return 0;
}