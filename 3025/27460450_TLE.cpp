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

set<int> se[30030][33];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);

    int R,C; cin>>R>>C;
    for (int i=1; i<=R; i++) cin>>(board[i]+1);

    for (int i=1; i<=C; i++) {
        where[i] = pi(R,i);
        for (int j=1; j<=R; j++) {
            if (board[j][i] == 'X') {
                where[i].x = j-1;
                break;
            }
        }
        se[where[i].x][where[i].y].insert(i);
    }

    int q; cin>>q;
    while (q--) {
        int ro,co; cin>>co;
        tie(ro,co) = where[co];
        while (1) {
            if (ro == R || board[ro+1][co] == 'X') break;
            if (board[ro+1][co] == '.') {
                ++ro;
            }
            else {
                if (co != 1 && board[ro][co-1] == '.' && board[ro+1][co-1] == '.') {
                    --co;
                }
                else if (co != C && board[ro][co+1] == '.' && board[ro+1][co+1] == '.') {
                    ++co;
                }
                else break;
            }
        }
        board[ro][co] = 'O';
        for (auto &i : se[ro][co]) {
            se[ro-1][co].insert(i);
            where[i] = pi(ro-1,co);
        }
    }
    for (int i=1; i<=R; i++) cout<<(board[i]+1)<<'\n';
    return 0;
}