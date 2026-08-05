#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n, L; cin >> n >> L;

    vector<int> A(n + 5);
    for (int i = 1; i <= n; i++) cin >> A[i];

    deque<int> dq;

    for (int i = 1; i <= n; i++) {
        while (sz(dq) && A[dq.back()] >= A[i]) dq.pop_back();
        while (sz(dq) && dq.front() <= i - L) dq.pop_front();
        dq.push_back(i);
        cout << A[dq.front()] << ' ';
    }
    cout << '\n';



    return 0;
}