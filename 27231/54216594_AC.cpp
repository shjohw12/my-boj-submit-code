#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;


int POW(int a, int b) {
    int ret = 1;
    for (; b > 0; b >>= 1, a = a * a) {
        if (b & 1) {
            ret = ret * a;
        }
    }
    return ret;
}


signed main() {
    int TC; cin >> TC;

    while (TC--) {
        string s; cin >> s;
        int n = sz(s);

        if (count(all(s), '0') + count(all(s), '1') == n) {
            cout << "Hello, BOJ 2023!" << '\n';
            continue;
        }


        vector<int> vs;
        vs.reserve(1LL << (n - 1));

        for (int bit = 0, lim = (1LL << (n - 1)); bit < lim; bit++) {
            string t;
            t.push_back(s[0]);
            int v = 0;
            for (int i = 0; i < n - 1; i++) {
                if (bit >> i & 1) {
                    // cout << "**" << endl << t << endl << "**" << endl;
                    v += stoll(t);
                    t.clear();
                }
                t.push_back(s[i + 1]);
            }
            v += stoll(t);
            vs.push_back(v);
        }

        sort(all(vs));
        vs.erase(unique(all(vs)), vs.end());


        int res = 0;

        for (int j = 1;; j++) {
            int av = 0;
            for (int i = 0; i < n; i++) {
                int v = s[i] - '0';
                av += POW(v, j);
                if (av > vs.back()) {
                    break;
                }
            }
            if (av > vs.back()) {
                break;
            }
            if (count(all(vs), av) > 0) {
                ++res;
            }
        }



        cout << res << '\n';
    }


    return 0;
}