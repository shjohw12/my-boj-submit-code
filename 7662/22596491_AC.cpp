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
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n;
        multiset<int> s;
        while (n--) {
            char c; int a; cin>>c>>a;
            if (c == 'D') {
                if (a == 1) {
                    if (zmrl(s)) s.erase(prev(s.end()));
                }
                else {
                    if (zmrl(s)) s.erase(s.begin());
                }
                continue;
            }
            s.insert(a);
        }
        if (zmrl(s)) cout << *prev(s.end()) << ' ' << *s.begin() << '\n';
        else cout << "EMPTY\n";
    }
    return 0;
}