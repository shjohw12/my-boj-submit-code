#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 1e6+5;

int mindiv[N];
bool flag[N];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int le,ri; cin>>le>>ri;
    int res = ri-le+1;
    for (int i=2; i<N; i+=2) mindiv[i] = 2;
    int L = (le + (le%4 ? 4 - le%4 : 0)),
    R = (ri - ri%4);
    for (int j=L; j<=R; j+=4) {
        if (!flag[j-le]) {
            flag[j-le] = true;
            res--;
        }
    }
    for (int i=3; i<N; i+=2) {
        if (mindiv[i]) continue;
        mindiv[i] = i;
        int ii = i*i;
        if (ii > ri) break;
        L = (le + (le%ii ? ii - le%ii : 0)),
        R = (ri - ri%ii);
        for (int j=L; j<=R; j+=ii) {
            if (!flag[j-le]) {
                flag[j-le] = true;
                res--;
            }
        }
        for (int j=ii; j<N; j+=i*2) mindiv[j] = i;
    }
    cout << res << '\n';
    return 0;
}