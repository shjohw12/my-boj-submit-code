#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

char A[1010][1010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int R,C; cin>>R>>C;
    for (int i=1; i<=R; i++) cin>>(A[i]+1);
    // M, S
    vector<int> mrowcnt(R+5, 0);
    vector<int> mcolcnt(C+5, 0);
    vector<int> srowcnt(R+5, 0);
    vector<int> scolcnt(C+5, 0);

    int M = 0, S = 0;

    for (int i=1; i<=R; i++) {
        for (int j=1; j<=C; j++) {
            if (A[i][j] == 'M') {
                mrowcnt[i]++;
                M++;
            }
            else if (A[i][j] == 'S') {
                srowcnt[i]++;
                S++;
            }
        }
    }

    for (int i=1; i<=C; i++) {
        for (int j=1; j<=R; j++) {
            if (A[j][i] == 'M') mcolcnt[i]++;
            else if (A[j][i] == 'S') scolcnt[i]++;
        }
    }

    map<int,int,greater<int> > mM, mS;

    for (int k=R-1; k; k--) {
        for (int i=1; i+k<=R; i++) {
            if (mrowcnt[i] && mrowcnt[i+k]) {
                int a = mrowcnt[i]*mrowcnt[i+k];
                mM[k] += a;
            }
            if (srowcnt[i] && srowcnt[i+k]) {
                int a = srowcnt[i]*srowcnt[i+k];
                mS[k] += a;
            }
        }
    }

    for (int k=C-1; k; k--) {
        for (int j=1; j+k<=C; j++) {
            if (mcolcnt[j] && mcolcnt[j+k]) {
                int a = mcolcnt[j]*mcolcnt[j+k];
                mM[k] += a;
            }
            if (scolcnt[j] && scolcnt[j+k]) {
                int a = scolcnt[j]*scolcnt[j+k];
                mS[k] += a;
            }
        }
    }

    int resm=0, ress=0;
    int cntm=0, cnts=0;

    for (auto &[dist, cnt] : mM) {
        if (cntm + cnt >= M*(M-1)/2) {
            resm += dist*(M*(M-1)/2 - cntm);
            break;
        }
        resm += dist*cnt;
        cntm += cnt;
    }

    for (auto &[dist, cnt] : mS) {
        if (cnts + cnt >= S*(S-1)/2) {
            ress += dist*(S*(S-1)/2 - cnts);
            break;
        }
        ress += dist*cnt;
        cnts += cnt;
    }

    cout<<resm<<' '<<ress<<'\n';


    return 0;
}