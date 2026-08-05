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
const int sq = 500;

char buf[250250];
int A[250250];
int Cnt[505][10];
int Sum[505];
int sumcnt[505];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m>>buf;
    for (int i=0; i<n; i++) A[i] = buf[i]-'0';
    for (int i=0; i<n; i++) {
        int q = i/sq;
        Sum[q] += A[i];
        Cnt[q][A[i]]++;
    }


    while (m--) {

        int le,ri; cin>>le>>ri;
        --le; --ri;

        int res = 0;

        if (le%sq != 0) {
            int q = le/sq;
            int ssumcnt = sumcnt[q];
            int lim = q*sq + sq;
            Sum[q] = 0;
            sumcnt[q] = 0;
            memset(Cnt[q], 0, sizeof Cnt[q]);
            for (int i=lim-sq; i<lim&&i<n; i++) {
                A[i] = (A[i]+ssumcnt)%10;
                if (le <= i && i <= ri) {
                    res += A[i];
                    if (++A[i] == 10) A[i] = 0;
                }
                Cnt[q][A[i]]++;
                Sum[q] += A[i];
            }
            if (q == ri/sq) {
                cout<<res<<'\n';
                continue;
            }
            le = lim;
        }


        if (ri%sq != sq-1) {
            int q = ri/sq;
            int ssumcnt = sumcnt[q];
            int lim = q*sq + sq;
            Sum[q] = 0;
            sumcnt[q] = 0;
            memset(Cnt[q], 0, sizeof Cnt[q]);
            for (int i=lim-sq; i<lim&&i<n; i++) {
                A[i] = (A[i]+ssumcnt)%10;
                assert(le <= i);
                if (i <= ri) {
                    res += A[i];
                    if (++A[i] == 10) A[i] = 0;
                }
                Cnt[q][A[i]]++;
                Sum[q] += A[i];
            }
            ri = lim - sq - 1;
        }

        if (ri<0) {
            cout<<res<<'\n';
            continue;
        }

        int lo = le/sq, hi = ri/sq;

        for (int i=lo; i<=hi; i++) {
            res += Sum[i];
            for (int j=0; j<10; j++) {
                res -= (j + sumcnt[i])/10*10*Cnt[i][j];
            }
            Sum[i] += i == (n-1)/sq ? (n-1)%sq + 1 : sq;
            sumcnt[i]++;
        }
        cout<<res<<'\n';
    }
    return 0;
}