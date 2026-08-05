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

int A[205];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,k; cin>>n>>k;
    for (int i=1; i<=2*n; i++) cin>>A[i];

    int res = 0;
    deque<int> dq;
    while (1) {
        ++res;
        rotate(A+1, A+2*n, A+2*n+1);
        for (auto &i : dq) ++i;
        deque<int> ndq;
        while (sz(dq)) {
            int top = dq.front(); dq.pop_front();
            if (top == n) continue;
            if (A[top+1] && !(sz(ndq) && ndq.back() == top+1)) {
                if (--A[top+1] == 0) --k;
                if (k == 0) break;
                if (top+1 != n) ndq.push_back(top+1);
            }
            else {
                ndq.push_back(top);
            }
        }

        if (k == 0) break;
        if (A[1] && !(sz(ndq) && ndq.back() == 1)) {
            ndq.push_back(1);
            if (--A[1] == 0) --k;
        }
        if (k == 0) break;
        swap(dq, ndq);
    }
    cout<<res<<'\n';

    return 0;
}