#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
constexpr ll INF = 0x3f3f3f3f3f3f3f3f;
constexpr ll MINF = 0xc0c0c0c0c0c0c0c0;

signed main() {

    int n;
    cin >> n;

    vector<int> arr(n);
    for (auto& x : arr) {
        cin >> x;
    }

    auto sorted = arr;
    sort(all(sorted));
    for (auto& x : arr) {
        x = lower_bound(all(sorted), x) - sorted.begin();
    }

    vector<char> vis(n);

    int res = 0;

    for (int i = 0; i < n; i++) {
        if (vis[i]) {
            continue;
        }

        vis[i] = true;

        int j = arr[i];

        int cnt = 1;

        while (i != j) {
            vis[j] = true;
            j = arr[j];
            ++cnt;
        }


        res += cnt - 1;
    }



    cout << res << '\n';



    return 0;
}