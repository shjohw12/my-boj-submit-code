#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    while (1) {
        int n; cin>>n;
        if (n == 0) break;

        vector<int> A(n);
        for (auto &i : A) cin>>i;

        int sum = 0;
        map<int,int> ma;

        for (int i=0; i<n; i++) {
            ++ma[sum += A[i]];
        }

        if (sum < 0) {
            cout<<0<<'\n';
            continue;
        }

        int res = ma.begin()->first >= 0;

        int level = 0;

        for (int i=0; i<n-1; i++) {
            level -= A[i];
            if (--ma[-level] == 0) ma.erase(-level);
            ++ma[sum - level];
            res += ma.begin()->first >= -level;
        }

        cout<<res<<'\n';
    }


    return 0;
}