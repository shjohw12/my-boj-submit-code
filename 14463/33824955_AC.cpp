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

    BIT(int st, int en) : node_size(en - st + 1), bias(1 - st), A(en - st + 1 + 5) {}

    // BIT(int st, int en, auto origin) : node_size(en - st + 1), bias(1 - st), A(en - st + 1 + 5) {
    //     for (int i = 1, j = st; j <= en; i++, j++) {
    //         A[i] = origin[j];
    //     }

    //     for (int i = 1; i <= node_size; i++) {
    //         int j = i + (i & -i);
    //         if (j <= node_size) {
    //             A[j] += A[i];
    //         }
    //     }
    // }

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

    // find idx with k-th element
    int find_kth(int k) {
        if (k <= 0) {
            return -1;
        }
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




    int n; cin >> n;

    vector<int> end(n + 5);

    vector<int> A(2 * n + 5);

    for (int i = 1; i <= 2 * n; i++) {
        cin >> A[i];
        end[A[i]] = i;
    }



    int res = 0;

    BIT tree(1, 2 * n);

    for (int i = 1; i <= 2 * n; i++) {
        int a = A[i];
        // start
        if (end[a] != i) {
            int b = end[a];
            tree.update(b, 1);
            res += tree.solve(b - 1);
        }
        // end
        else {
            tree.update(i, -1);
        }
    }


    cout << res << '\n';


    return 0;
}