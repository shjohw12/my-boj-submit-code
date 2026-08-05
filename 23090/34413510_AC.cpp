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

    priority_queue<int> small;
    priority_queue<int, vector<int>, greater<int>> big;

    int xx = 0;

    int left = 0, right = 0;

    for (int i = 1; i <= n; i++) {
        int x, y; cin >> x >> y;
        xx += abs(x);
        if (sz(small) > sz(big)) {
            big.push(y);
            right += y + int(1e9);
        }
        else {
            small.push(y);
            left += int(1e9) - y;
        }

        while (sz(small) && sz(big) && small.top() > big.top()) {
            int s = small.top(); small.pop();
            int b = big.top(); big.pop();

            right += s - b;

            left += s - b;

            small.push(b); big.push(s);
        }

        int mid = small.top();


        cout << mid << ' ' << xx + right - (i / 2) * (mid + int(1e9)) + left - (i - (i / 2)) * (int(1e9) - mid) << '\n';

    }






    return 0;
}