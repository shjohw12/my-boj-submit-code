#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int A[1000100];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    stack<int> st;
    vector<int> res;
    res.pb(-1);
    st.push(A[n]);
    for (int i=n-1; i>=1; i--) {
        while (zmrl(st) && st.top()<=A[i]) st.pop();
        res.pb(zmrl(st) ? st.top() : -1);
        st.push(A[i]);
    }
    reverse(ahen(res));
    for (auto &cur: res) {
        cout<<cur<<' ';
    }
    cout<<'\n';
    return 0;
}