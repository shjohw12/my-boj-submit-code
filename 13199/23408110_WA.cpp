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
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int p,m,f,c; cin>>p>>m>>f>>c;
        int init = (m/p)*c;
        init = init/f*c + init%f;
        cout << (c+init)/(f-c) + ((c+init)%(f-c) ? 0 : -1) << '\n';
    }
    return 0;
}