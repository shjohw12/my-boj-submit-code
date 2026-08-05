#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int dx[] = {-1, 0, 1, 0};
const int dy[] = {0, -1, 0, 1};


int A[55][55];
int Idx[55][55];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) cin>>A[i][j];
    }

    list<int> li;

    for (int i=n/2, j=n/2, step=0, dir=1, idx=-1;; dir=(dir+1)%4) {
        if (dir&1) ++step;
        for (int tt=step; tt; tt--) {
            i += dx[dir], j += dy[dir];
            Idx[i][j] = ++idx;
            if (A[i][j]) li.push_back(A[i][j]);
            if (i==0 && j==0) break;
        }
        if (i==0 && j==0) break;
    }

    using pp = pair<list<int>::iterator,int>;

    int res = 0;

    while (m--) {
        int dir,len; cin>>dir>>len;
        if (dir==1) dir=0;
        else if (dir==3) dir=1;
        else if (dir==4) dir=3;

        vector<list<int>::iterator> ers;
        int i = n/2, j = n/2;

        while (len--) {
            i += dx[dir], j += dy[dir];
            if (sz(li) <= Idx[i][j]) break;
            auto it = li.begin();
            advance(it, Idx[i][j]);
            ers.push_back(it);
        }

        for (auto &it : ers) {
            li.erase(it);
        }

        auto it = li.begin();

        vector<pp> st;

        while (it != li.end()) {

            auto jt = next(it);
            int cnt = 1;
            for (; jt != li.end(); ++jt) {
                if (*it == *jt) {
                    ++cnt;
                }
                else break;
            }


            if (sz(st) && *st.back().x == *it) {
                st.back().y += cnt;
            }
            else {
                st.push_back(pp(it, cnt));
            }

            if (st.back().y >= 4) {
                res += *st.back().x * st.back().y;
                st.pop_back();
            }

            it = jt;
        }

        list<int> li_nxt;

        for (auto &[it, cnt] : st) {
            li_nxt.push_back(cnt);
            if (sz(li_nxt) == n*n - 1) break;
            li_nxt.push_back(*it);
            if (sz(li_nxt) == n*n - 1) break;
        }


        swap(li, li_nxt);
    }

    cout<<res<<'\n';

    return 0;
}