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



    int n; cin >> n;

    vector<int> v[1010];

    v[0].push_back(1);

    for (int i = 2; i <= n; i++) {
        cout << 2 << ' ';
        cout << 1 << ' ' << i << endl;
        int ret; cin >> ret;
        v[ret - 1].push_back(i);
    }

    vector<pi> res;

    for (auto j : v[1]) {
        res.push_back(pi(1, j));
    }


    vector<int> up(1, 1);


    for (int i = 2; i <= n; i++) {
        if (sz(v[i]) == 0) {
            continue;
        }
        for (auto j : v[i]) {

            int here = -1;

            for (int le = 0, ri = sz(v[i - 1]) - 1; le <= ri;) {
                int mid = (le + ri) / 2;

                int S = sz(up) + mid - le + 1 + 1;

                cout << S << '\n';
                for (auto it : up) {
                    cout << it << ' ';
                }
                for (int it = le; it <= mid; it++) {
                    cout << v[i - 1][it] << ' ';
                }

                cout << j << endl;

                int ret; cin >> ret;

                if (ret == S) {
                    if (le == ri) {
                        here = le;
                        break;
                    }

                    ri = mid;
                }
                else {
                    le = mid + 1;
                }
            }

            assert(~here);

            res.push_back(pi(v[i - 1][here], j));
        }

        for (auto j : v[i - 1]) {
            up.push_back(j);
        }

    }


    cout << "!" << '\n';
    for (auto [i, j] : res) {
        cout << i << ' ' << j << '\n';
    }
    cout << endl;



    return 0;
}