#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


vector<int> a;

int K;
int res = inf;


// 조합
void dfs(int idx, int cnt, vector<int> &A, vector<int> &choice) {
    if (!cnt) {
        auto B = a;
        for (auto i : choice) {
            B[i] = max(int(1), B[i] - 1);
        }

        int here = inf;

        for (int le = 1, ri = 1e13; le <= ri;) {
            int mid = (le + ri) / 2;

            int cook = 0;

            for (auto i : B) {
                cook += mid / i;
            }

            if (cook >= K) {
                here = mid;
                ri = mid - 1;
            }
            else {
                le = mid + 1;
            }
        }

        res = min(res, here);
        return;
    }

    for (int i = idx; i < sz(A); i++) {
        choice.push_back(A[i]);
        // dfs(i + 1, cnt - 1, A, choice);

        // 중복조합
        dfs(i, cnt - 1, A, choice);
        choice.pop_back();
    }
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n, C; cin >> n >> K >> C;
    a.resize(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    vector<int> A(n);
    iota(all(A), 0);
    vector<int>_;
    dfs(0, C, A, _);

    cout << res << '\n';

    return 0;
}