#include<bits/stdc++.h>
#define int long long
#define double long double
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
    // a*x + b, 교점 cross
    int a,b;
    double cross;
    line(int a, int b) {
        this->a = a;
        this->b = b;
        this->cross = 0;
    }
};

int A[100100];
int B[100100];
int dp[100100];
vector<line> st;

double crosspoint(line x, line y) {
    return (y.b-x.b)/(x.a-y.a);
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<=n; i++) cin>>B[i];
    dp[1] = 0;
    for (int i=2; i<=n; i++) {
        line cur(B[i-1], dp[i-1]);
        while (zmrl(st)) {
            cur.cross = crosspoint(st.back(), cur);
            if (st.back().cross < cur.cross) break;
            st.pop_back();
        }
        st.pb(cur);
        int x = A[i];
        int le=0, ri=zmrl(st)-1, idx;
        while (le<=ri) {
            int mid = le+ri>>1;
            if (st[mid].cross < x) {
                le=mid+1;
                idx=mid;
            }
            else {
                ri=mid-1;
            }
        }
        dp[i] = st[idx].a * x + st[idx].b;
    }
    cout<<dp[n]<<'\n';
    return 0;
}