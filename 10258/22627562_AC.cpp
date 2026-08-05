#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

string s;
int pw[35];

int f(int le, int ri, int x) {
    if (le > ri) return 0;
    if (x == 1) {
        if (s[le] == '1') return f(le+1, ri, 0);
        return f(le+1, ri, 1) + pw[ri-le];
    }
    if (s[le] == '0') return f(le+1, ri, 0);
    return f(le+1, ri, 1) + pw[ri-le];
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    pw[0] = 1;
    for (int i=1; i<35; i++) pw[i] = pw[i-1]*2;
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        cin>>s;
        int res = 0;
        for (int i=0; i<zmrl(s); i++) {
            if (s[i] == '1') {
                res = f(i+1, zmrl(s)-1, 1) + pw[zmrl(s)-1-i];
                break;
            }
        }
        cout << res << '\n';
    }
    return 0;
}