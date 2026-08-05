#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int eea(int a, int b, int &x, int &y) {
    if (!b) {
        x=1, y=0;
        return a;
    }
    int g = eea(b, a%b, x, y);
    y = x-(x=y)*(a/b);
    return g;
}

// ax == b (mod m)
// cx == d (mod n)
int crt(int a, int b, int m, int c, int d, int n) {
    int inv,_;
    int g = eea(a,m,inv,_);
    if (b%g) return -1;
    b/=g;
    m/=g;
    // 역원 곱해서 계수 1로 만들기
    b*=inv;

    g = eea(c,n,inv,_);
    if (d%g) return -1;
    d/=g;
    n/=g;
    // 역원 곱해서 계수 1로 만들기
    d*=inv;

    g = eea(m,n,inv,_);
    // m, n이 서로소가 아니라면, b == d (mod g) 여야함
    if (b%g != d%g) return -1;
    m/=g;
    int lcm = n*m;
    return ((m*inv*(d-b) + b)%lcm + lcm)%lcm;
}

int pw(int a, int b, int mod) {
    if (b==0) return 1;
    if (b==1) return a;
    int p = pw(a, b>>1, mod);
    if (b&1) return p*p%mod*a%mod;
    return p*p%mod;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int TC; cin>>TC;
    int comb[40][40];
    memset(comb, 0, sizeof comb);
    comb[0][0] = 1;
    for (int i=1; i<40; i++) {
        comb[i][0] = 1;
        for (int j=1; j<=i; j++) {
            comb[i][j] = comb[i-1][j] + comb[i-1][j-1];
        }
    }
    int val[30];
    val[1] = 1;
    for (int i=2; i<27; i++) {
        int ii=i;
        while (ii%3==0) ii/=3;
        val[i]=val[i-1]*ii%27;
    }
    for (int tc=1; tc<=TC; tc++) {
        int n,k; cin>>n>>k;
        if (k==n || k==0) {
            cout<<1<<'\n';
            continue;
        }
        int cnt3=0;
        for (int i=3; i<=n; i*=3) {
            cnt3 += n/i - k/i - (n-k)/i;
        }
        int r27=1, r11=1, r13=1, r37=1;
        if (cnt3>=3) r27=0;
        else {
            int q = n/27, r = n%27;
            int a = pw(val[26], q, 27)*val[r]%27;
            q = k/27, r = k%27;
            int b = pw(val[26], q, 27)*val[r]%27;
            int binv,cinv,_;
            eea(b, 27, binv, _);
            binv = (binv%27+27)%27;
            q = (n-k)/27, r = (n-k)%27;
            int c = pw(val[26], q, 27)*val[r]%27;
            eea(c, 27, cinv, _);
            cinv = (cinv%27+27)%27;
            r27 = a*binv%27*cinv%27;
            while (cnt3--) r27=r27*3%27;
        }
        int nn=n, kk=k;
        while (r11 && kk) {
            r11=r11*(comb[nn%11][kk%11]%11)%11;
            nn/=11; kk/=11;
        }
        nn=n, kk=k;
        while (r13 && kk) {
            r13=r13*(comb[nn%13][kk%13]%13)%13;
            nn/=13; kk/=13;
        }
        nn=n, kk=k;
        while (r37 && kk) {
            r37=r37*(comb[nn%37][kk%37]%37)%37;
            nn/=37; kk/=37;
        }
        int res = crt(1, r27, 27, 1, r11, 11);
        res = crt(1, res, 27*11, 1, r13, 13);
        res = crt(1, res, 27*11*13, 1, r37, 37);
        cout<<res<<'\n';
    }
    return 0;
}