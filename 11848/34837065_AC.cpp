#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



struct BIT {
    int node_size, bias;
    vector<int> A;

    BIT(int st, int en) : node_size(en - st + 1), bias(1 - st), A(node_size + 5) {}

    BIT(int st, int en, auto origin) : node_size(en - st + 1), bias(1 - st), A(node_size + 5) {
        for (int i = 1, j = st; j <= en; i++, j++) {
            A[i] = origin[j];
        }

        for (int i = 1; i <= node_size; i++) {
            int j = i + (i & -i);
            if (j <= node_size) {
                A[j] += A[i];
            }
        }
    }

    int solve(int idx) {
        idx += bias;
        int ret = 0;
        for (; idx; idx ^= idx & -idx) {
            ret += A[idx];
        }
        return ret;
    }

    void update(int idx, int val) {
        idx += bias;
        for (; idx <= node_size; idx += idx & -idx) {
            A[idx] += val;
        }
    }

    int find_kth(int k) {
        int sum = 0, pos = 0;
        for (int i = __lg(node_size); i >= 0; i--) {
            int pos_nxt = pos | (1 << i);
            if (pos_nxt < node_size && sum + A[pos_nxt] < k) {
                pos = pos_nxt;
                sum += A[pos];
            }
        }
        return pos + 1 - bias;
    }
};



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, M, S; cin >> n >> M >> S;
    vector<pi> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i].first >> a[i].second;
    }

    sort(all(a));

    vector<pi> bzip, czip;

    for (int i = 0; i < n; i++) {
        bzip.emplace_back(a[i].second, i);
        czip.emplace_back(a[i].second - a[i].first, i);
    }

    sort(all(bzip), greater<pi>());
    sort(all(czip), greater<pi>());

    BIT bset(0, n - 1), btree(0, n - 1);
    BIT cset(0, n - 1), ctree(0, n - 1);

    int res = 0;

    int sum = 0;

    for (int i = n - 1; i >= n - M; i--) {
        sum += a[i].first;
        int idx = lower_bound(all(czip), pi(a[i].second - a[i].first, i), greater<pi>()) - czip.begin();
        cset.update(idx, 1);
        ctree.update(idx, a[i].second - a[i].first);
    }
    for (int i = 0; i < n - M; i++) {
        int idx = lower_bound(all(bzip), pi(a[i].second, i), greater<pi>()) - bzip.begin();
        bset.update(idx, 1);
        btree.update(idx, a[i].second);
    }

    for (int i = n - M, j = 0;; j++) {
        int cur = sum;

        if (j > 0) {
            cur += ctree.solve(cset.find_kth(j));
        }

        if (S - j > 0) {
            cur += btree.solve(bset.find_kth(S - j));
        }

        res = max(res, cur);

        if (i == n - M - S) {
            break;
        }

        --i;
        sum += a[i].first;
        int idx = lower_bound(all(czip), pi(a[i].second - a[i].first, i), greater<pi>()) - czip.begin();
        cset.update(idx, 1);
        ctree.update(idx, a[i].second - a[i].first);

        idx = lower_bound(all(bzip), pi(a[i].second, i), greater<pi>()) - bzip.begin();
        bset.update(idx, -1);
        btree.update(idx, -a[i].second);
    }



    cout << res << '\n';





    return 0;
}