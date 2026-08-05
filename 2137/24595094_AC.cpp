#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int gcd(int x, int y) {
    return y ? gcd(y, x%y) : x;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int q,p; cin>>q>>p;
    int rp, rq;
    int dp=1, dq=32767;
    for (int i=1; i<=32767; i++) {
        int x = i*q/p;
        for (int le=x; le>=0; le--) {
            if (le == q && i == p) continue;
            if (gcd(le, i) == 1 || le==0) {
                int tq = q*i-le*p, tp = p*i;
                int g = gcd(tp, tq);
                tq /= g, tp /= g;
                if (tq*dp < tp*dq) {
                    dp = tp, dq = tq;
                    rp = i, rq = le;
                }
                break;
            }
        }
        for (int ri=x+1;; ri++) {
            if (ri == q && i == p) continue;
            if (gcd(ri, i) == 1) {
                int tq = ri*p-q*i, tp = p*i;
                int g = gcd(tp, tq);
                tq /= g, tp /= g;
                if (tq*dp < tp*dq) {
                    dp = tp, dq = tq;
                    rp = i, rq = ri;
                }
                break;
            }
        }
    }
    cout<<rq<<' '<<rp<<'\n';
    return 0;
}