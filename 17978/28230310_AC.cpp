#include<bits/stdc++.h>
#define int ll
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
const double eps = 1e-9;

struct _P {
    double x,y,z;

    _P operator+(_P O) {
        return {x + O.x, y + O.y, z + O.z};
    }
    _P operator-(_P O) {
        return {x - O.x, y - O.y, z - O.z};
    }
    _P det(_P O) {
        return {y*O.z - z*O.y, -(x*O.z - z*O.x), x*O.y - y*O.x};
    }
    double dot(_P O) {
        return x*O.x + y*O.y + z*O.z;
    }
};

_P P[105];

int sign(double x) { return x < -eps ? -1 : x > eps; }

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(6);
    int n,k; cin>>n>>k;
    if (n == 1) {
        cout<<"0.000000"<<'\n';
        return 0;
    }
    _P p = {0,0,0};
    for (int i=1; i<=n; i++) {
        cin>>P[i].x>>P[i].y>>P[i].z;
        p = p + P[i];
    }
    if (k == 1) {
        p.x /= n, p.y /= n, p.z /= n;
        double res = 0;
        for (int i=1; i<=n; i++) {
            _P cur = p - P[i];
            res += cur.dot(cur);
        }
        cout<<res<<'\n';
        return 0;
    }

    if (n == 2) {
        cout<<"0.000000"<<'\n';
        return 0;
    }

    int I[3];

    double res = 1e18;

    for (I[0]=1; I[0]<=n; I[0]++) {

        for (I[1]=I[0]+1; I[1]<=n; I[1]++) {

            for (I[2]=I[1]+1; I[2]<=n; I[2]++) {

                _P N = (P[I[1]] - P[I[0]]).det(P[I[2]] - P[I[0]]);

                _P P1 = {0,0,0};
                int cnt1 = 0;
                _P P2 = {0,0,0};
                int cnt2 = 0;

                for (int i=1; i<=n; i++) {
                    if (i == I[0] || i == I[1] || i == I[2]) continue;

                    int si = sign(N.dot(P[i] - P[I[0]]));
                    assert(si);
                    if (si == 1) {
                        P1 = P1 + P[i];
                        cnt1++;
                    }
                    else {
                        P2 = P2 + P[i];
                        cnt2++;
                    }

                }



                for (int msk=0; msk<8; msk++) {

                    _P C1 = P1;
                    int ccnt1 = cnt1;
                    _P C2 = P2;
                    int ccnt2 = cnt2;

                    for (int i=0; i<3; i++) {
                        if (msk & (1<<i)) {
                            C1 = C1 + P[I[i]];
                            ccnt1++;
                        }
                        else {
                            C2 = C2 + P[I[i]];
                            ccnt2++;
                        }
                    }

                    C1.x /= ccnt1, C1.y /= ccnt1, C1.z /= ccnt1;
                    C2.x /= ccnt2, C2.y /= ccnt2, C2.z /= ccnt2;

                    double ret = 0;

                    for (int i=1; i<=n; i++) {
                        if (i == I[0]) {
                            _P cur = (msk & 1 ? C1 : C2) - P[i];
                            ret += cur.dot(cur);
                        }
                        else if (i == I[1]) {
                            _P cur = (msk & 2 ? C1 : C2) - P[i];
                            ret += cur.dot(cur);
                        }
                        else if (i == I[2]) {
                            _P cur = (msk & 4 ? C1 : C2) - P[i];
                            ret += cur.dot(cur);
                        }
                        else {
                            int si = sign(N.dot(P[i] - P[I[0]]));
                            assert(si);
                            if (si == 1) {
                                _P cur = C1 - P[i];
                                ret += cur.dot(cur);
                            }
                            else {
                                _P cur = C2 - P[i];
                                ret += cur.dot(cur);
                            }
                        }
                    }
                    res = min(res, ret);
                }
            }
        }
    }
    cout<<res<<'\n';
    return 0;
}