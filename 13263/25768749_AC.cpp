#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

struct line {
    int a,b;
    double cross;
    line(int a, int b) {
        this->a = a;
        this->b = b;
        this->cross = 0;
    }
};

double crosspoint(line x, line y) {
    return (y.b-x.b)/(x.a-y.a);
}

int A[100100];
int B[100100];
int dp[100100];
vector<line> st;

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<=n; i++) cin>>B[i];
    int it = 0;
    for (int i=2; i<=n; i++) {
        line cur = line(B[i-1], dp[i-1]);
        while (zmrl(st)) {
            cur.cross = crosspoint(st.back(), cur);
            if (cur.cross > st.back().cross) break;
            st.pop_back();
        }
        st.pb(cur);
        while (it+1 < zmrl(st) && st[it+1].cross < A[i]) ++it;
        dp[i] = st[it].a * A[i] + st[it].b;
    }
    cout<<dp[n]<<'\n';
    return 0;
}