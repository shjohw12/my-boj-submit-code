#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int S,F,M; cin>>S>>F>>M;
    int res = 1;
    for (int i=2; i<=M; i++) {
        if ((S+i)/i*i <= S+F) res = i;
    }
    cout << res << '\n';
    return 0;
}