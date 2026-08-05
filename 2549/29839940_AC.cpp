#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int B[][4] = {
    {1,2,3,4},
    {5,6,7,8},
    {9,10,11,12},
    {13,14,15,16}
};

int A[4][4];

using ti = tuple<int,int,int>;

vector<ti> res;

bool dfs(int lastr, int lastc, int left) {
    if (left == 0) {
        for (int i=0; i<4; i++) {
            for (int j=0; j<4; j++) {
                if (A[i][j] != B[i][j]) return 0;
            }
        }
        return 1;
    }

    if (left <= 2) {
        int cnt = 0;
        for (int i=0; i<4; i++) {
            for (int j=0; j<4; j++) {
                if (A[i][j] != B[i][j]) ++cnt;
            }
        }
        if (left == 1 && cnt != 4) return 0;
        if (left == 2 && cnt != 7 && cnt != 8) return 0;
    }

    for (int i=lastr+1; i<4; i++) {
        for (int j=1; j<=3; j++) {
            int t = A[i][3];
            for (int k=3; k; k--) {
                A[i][k] = A[i][k-1];
            }
            A[i][0] = t;
            if (dfs(i, -1, left - 1)) {
                res.push_back(ti(1, i+1, j));
                return 1;
            }
        }
        int t = A[i][3];
        for (int k=3; k; k--) {
            A[i][k] = A[i][k-1];
        }
        A[i][0] = t;
    }

    for (int i=lastc+1; i<4; i++) {
        for (int j=1; j<=3; j++) {
            int t = A[3][i];
            for (int k=3; k; k--) {
                A[k][i] = A[k-1][i];
            }
            A[0][i] = t;
            if (dfs(-1, i, left - 1)) {
                res.push_back(ti(2, i+1, j));
                return 1;
            }
        }
        int t = A[3][i];
        for (int k=3; k; k--) {
            A[k][i] = A[k-1][i];
        }
        A[0][i] = t;
    }

    return 0;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    for (int i=0; i<4; i++) {
        for (int j=0; j<4; j++) cin>>A[i][j];
    }

    for (int i=1; i<=7; i++) {
        if (dfs(-1, -1, i)) break;
    }

    cout<<sz(res)<<'\n';
    reverse(all(res));
    for (auto [x,y,z] : res) cout<<x<<' '<<y<<' '<<z<<'\n';

    return 0;
}