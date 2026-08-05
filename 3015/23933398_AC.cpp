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

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int a; cin>>a;
    stack<pii> st;
    st.push({a,1});
    int res = 0;
    for (int i=1; i<n; i++) {
        cin>>a;
        while (zmrl(st)&&st.top().fi<a) {
            res+=st.top().se;
            st.pop();
        }
        if (zmrl(st)&&st.top().fi==a) {
            int tmp=st.top().se;
            res+=tmp;
            st.pop();
            if (zmrl(st)) res++;
            st.push({a,tmp+1});
        }
        else {
            if (zmrl(st)) res++;
            st.push({a,1});
        }
    }
    cout<<res<<'\n';
    return 0;
}