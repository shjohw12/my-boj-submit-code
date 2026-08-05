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
        }

        v.emplace_back(B[i], dp);
    }









    return 0;
}