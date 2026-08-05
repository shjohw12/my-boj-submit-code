#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int S[200200];
int A[200200];
int B[200200];



signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);


    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> S[i];
        A[i] = i * S[i];
        A[i] += A[i - 1];
        B[i] = S[i];
        B[i] += B[i - 1];
    }


    int res = minf;

    vector<pi> v(1, pi(0, 0));

    auto cross = [&](pi a, pi b)->double {
        return (b.second - a.second) / double(a.first - b.first);
    };

    auto get = [&](pi a, int x)->int {
        return a.first * x + a.second;
    };

    for (int i = 1; i <= n; i++) {
        int x = -B[i];

        v.emplace_back(i, i * B[i] - A[i]);

        while (sz(v) >= 3 && cross(v[sz(v) - 3], v[sz(v) - 2]) > cross(v[sz(v) - 2], v.back())) {
            swap(v[sz(v) - 2], v.back());
            v.pop_back();
        }

        int here = 0;

        for (int le = 0, ri = sz(v) - 1; le <= ri;) {
            if (le == ri) {
                if (get(v[le], x) > get(v[here], x)) {
                    here = le;
                }
                break;
            }
            int mid = (le + ri) / 2;

            if (get(v[mid], x) > get(v[mid + 1], x)) {
                here = mid;
                ri = mid - 1;
            }
            else {
                le = mid + 1;
            }

        }

        res = max(res, get(v[here], x) + A[i]);
    }



    cout << res << '\n';





    return 0;
}