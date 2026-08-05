#include <bits/stdc++.h>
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
    int TC = 0;
    while (++TC) {
        int L,R,B; cin>>L>>R>>B;
        if (!L) break;
        cout << "Test " << TC << ": ";
        vector<int> v(R+5, 1);
        v[1] = 0;
        for (int i=2; i<=R/2; i++) {
            int ii = i*2;
            if (ii < L) {
                ii = L%i ? L+i-L%i : L;
            }
            for (int j=ii; j<=R; j+=i) v[j] += i;
        }
        int res = 0;
        for (int i=L; i<=R; i++) {
            v[i] -= i;
            if (abs(v[i]) <= B) res++;
        }
        cout << res << '\n';
    }
    return 0;
}