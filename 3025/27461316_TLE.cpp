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

char board[30030][33];
// <행, 열>
pi where[33];

vector<int> v[30030][33];
set<int> wall[33];
set<int> stone[33];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);

    int R,C; cin>>R>>C;
    for (int i=1; i<=R; i++) cin>>(board[i]+1);

    for (int i=1; i<=C; i++) {
        where[i] = pi(R,i);
        for (int j=1; j<=R; j++) {
            if (board[j][i] == 'X') {
                where[i].x = min(where[i].x, j-1);
                wall[i].insert(j);
            }
        }
        v[where[i].x][where[i].y].pb(i);
    }

    int q; cin>>q;
    while (q--) {
        int ro,co; cin>>co;
        tie(ro,co) = where[co];
        while (1) {
            if (ro == R || board[ro+1][co] == 'X') break;
            if (board[ro+1][co] == 'O') {
                if (co != 1 && board[ro][co-1] == '.' && board[ro+1][co-1] == '.') {
                    --co;
                }
                else if (co != C && board[ro][co+1] == '.' && board[ro+1][co+1] == '.') {
                    ++co;
                }
                else break;
            }
            auto it = wall[co].upper_bound(ro);
            auto iit = stone[co].upper_bound(ro);
            if (it == wall[co].end() && iit == stone[co].end()) {
                ro = R;
                break;
            }
            if (it == wall[co].end()) {
                ro = *iit - 1;
                continue;
            }
            if (iit == stone[co].end()) {
                ro = *it - 1;
                break;
            }
            if (*it < *iit) {
                ro = *it - 1;
                break;
            }
            ro = *iit - 1;
        }
        board[ro][co] = 'O';
        stone[co].insert(ro);
        for (auto &i : v[ro][co]) {
            v[ro-1][co].pb(i);
            where[i] = pi(ro-1,co);
        }
    }
    for (int i=1; i<=R; i++) cout<<(board[i]+1)<<'\n';
    return 0;
}