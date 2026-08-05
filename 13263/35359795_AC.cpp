#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int A[100100];
int B[100100];



signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);


    int n; cin >> n;
    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }

    for (int i = 1; i <= n; i++) {
        cin >> A[i];
    }
    for (int i = 1; i <= n; i++) {
        cin >> B[i];
    }

    vector<pi> v;
    v.emplace_back(B[1], 0);

    int top = 0;

    auto get = [&](pi f, int x)->int {
        return f.first * x + f.second;
    };

    auto cross = [&](pi l, pi r)->double {
        return (l.second - r.second) / double(r.first - l.first);
    };

    for (int i = 2; i <= n; i++) {
        int x = A[i];

        while (top != sz(v) - 1) {
            if (get(v[top], x) > get(v[top + 1], x)) {
                ++top;
            }
            else {
                break;
            }
        }

        int dp = get(v[top], x);

        if (i == n) {
            cout << dp << '\n';
            break;
        }

        v.emplace_back(B[i], dp);

        while (sz(v) >= 3 && cross(v[sz(v) - 3], v[sz(v) - 2]) > cross(v[sz(v) - 2], v[sz(v) - 1])) {
            swap(v[sz(v) - 2], v[sz(v) - 1]);
            v.pop_back();
        }
    }









    return 0;
}