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
vector<pi> st[33];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);

    int R,C; cin>>R>>C;
    for (int i=1; i<=R; i++) cin>>(board[i]+1);
    for (int i=1; i<=C; i++) st[i].pb(pi(1,i));
    int q; cin>>q;
    while (q--) {
        int idx; cin>>idx;
        int ro,co;
        while (1) {
            assert(sz(st[idx]));
            tie(ro,co) = st[idx].back();
            st[idx].pop_back();
            if (board[ro][co] == '.') break;
        }
        while (1) {
            st[idx].pb(pi(ro,co));
            if (ro == R || board[ro+1][co] == 'X') break;
            if (board[ro+1][co] == '.') {
                ++ro;
            }
            else {
                if (co != 1 && board[ro][co-1] == '.' && board[ro+1][co-1] == '.') {
                    --co; ++ro;
                }
                else if (co != C && board[ro][co+1] == '.' && board[ro+1][co+1] == '.') {
                    ++co; ++ro;
                }
                else break;
            }
        }
        board[ro][co] = 'O';
        st[idx].pop_back();
    }
    for (int i=1; i<=R; i++) cout<<(board[i]+1)<<'\n';
    return 0;
}