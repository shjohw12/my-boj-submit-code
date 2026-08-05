#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int A[100100];
    for (int i=1; i<=n; i++) cin>>A[i];
    A[n+1] = 0;
    stack<int> st;
    int res = 0;
    for (int i=1; i<=n+1; i++) {
        while (zmrl(st) && A[st.top()] >= A[i]) {
            int cur = st.top(); st.pop();
            int prv = zmrl(st) ? st.top() : 0;
            res = max(res, (i-prv-1)*A[cur]);
        }
        st.push(i);
    }
    cout<<res<<'\n';
    return 0;
}