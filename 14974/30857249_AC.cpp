#include<bits/stdc++.h>
#define int ll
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
        int n,x,y; cin>>n>>x>>y;
        if (n == 0) break;
        vector<bool> flip(n);
        // 칸이 2^i 개 일 때 위치가 바뀜?
        x = (1LL<<n) + 1 - x;
        for (int i=0,j=x,k=1LL<<n; i<n; i++, k/=2) {
            if (j > k/2) {
                flip[i] = 1;
                j = k + 1 - j;
            }
        }
        string res;

        for (int i=n-1,j=y,k=1LL<<n; i>=0; i--, k/=2) {
            if (flip[i]) {
                if (j > k/2) {
                    res.push_back('R');
                    j = k + 1 - j;
                }
                else {
                    res.push_back('L');
                    j = k + 1 - j;
                    j -= k / 2;
                }
            }
            else {
                if (j > k/2) {
                    res.push_back('L');
                    j -= k / 2;
                }
                else {
                    res.push_back('R');
                }
            }
        }

        cout<<res<<'\n';
    }


    return 0;
}