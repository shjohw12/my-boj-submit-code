#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int fail[1001001];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    char A[1001001];
    while (1) {
        cin>>(A+1);
        if (A[1] == '.') break;
        int n = strlen(A+1);
        for (int i=2,j=1; i<=n; i++) {
            while (j>1 && A[i] != A[j]) j = fail[j-1] + 1;
            if (A[i] == A[j]) fail[i] = j++;
            else fail[i] = 0;
        }
        bool yes = false;
        for (int i=n; i; i--) {
            if (fail[n]*i == n*(i-1)) {
                cout<<i<<'\n';
                yes = true;
                break;
            }
        }
        if (!yes) cout<<1<<'\n';
    }
    return 0;
}