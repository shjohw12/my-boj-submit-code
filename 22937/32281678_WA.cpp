#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;




signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int TC; cin >> TC;
    while (TC--) {
        string buf; cin >> buf;
        reverse(all(buf));
        bool neg = 0;
        if (buf.back() == '-') {
            neg = 1;
            buf.pop_back();
        }
        int a = (buf.back() - '0') * 1000000000LL;
        buf.pop_back();
        buf.pop_back();
        reverse(all(buf));
        a += stoll(buf);
        if (neg) a = -a;

        cin >> buf;
        reverse(all(buf));
        neg = 0;

        if (buf.back() == '-') {
            neg = 1;
            buf.pop_back();
        }
        int b = (buf.back() - '0') * 1000000000LL;
        buf.pop_back();
        buf.pop_back();
        reverse(all(buf));
        b += stoll(buf);
        if (neg) b = -b;

        __int128 c = __int128(a) * b;

        cout << ll(c / 1000000000000000000LL) << '.';

        if (c < 0) c = -c;

        string t = to_string(ll(c % 1000000000000000000LL));

        reverse(all(t));
        while (sz(t) < 18) t.push_back('0');
        reverse(all(t));
        cout << t << '\n';
    }


    return 0;
}