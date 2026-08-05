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
list<int> dq[1001001];

int Cnt[100100];
int bucket[405];



struct Query {
    int l, r, idx;
    bool operator<(Query O) {
        if (l / 300 != O.l / 300) {
            return l < O.l;
        }
        return r < O.r;
    }
};



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, K; cin >> n >> K;
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
        A[i] += A[i - 1];
        if (A[i] >= K) {
            A[i] -= K;
        }
    }

    // 0~n

    int Q; cin >> Q;
    vector<Query> query(Q);

    for (int i = 0; i < Q; i++) {
        auto &[l, r, idx] = query[i];
        cin >> l >> r;
        --l;
        idx = i;
    }

    sort(all(query));

    vector<int> res(Q);

    for (int q = 0, lp = 0, rp = -1; q < Q; q++) {
        auto [l, r, idx] = query[q];

        while (rp < r) {
            ++rp;
            int v = A[rp];

            if (sz(dq[v])) {
                int prv = dq[v].back() - dq[v].front();
                --Cnt[prv];
                --bucket[prv / 300];
            }

            dq[v].push_back(rp);
            int cur = dq[v].back() - dq[v].front();
            ++Cnt[cur];
            ++bucket[cur / 300];
        }
        while (lp > r) {
            --lp;
            int v = A[lp];

            if (sz(dq[v])) {
                int prv = dq[v].back() - dq[v].front();
                --Cnt[prv];
                --bucket[prv / 300];
            }

            dq[v].push_front(lp);
            int cur = dq[v].back() - dq[v].front();
            ++Cnt[cur];
            ++bucket[cur / 300];
        }
        while (rp > r) {
            int v = A[rp];
            int prv = dq[v].back() - dq[v].front();
            --Cnt[prv];
            --bucket[prv / 300];

            dq[v].pop_back();
            if (sz(dq[v])) {
                int cur = dq[v].back() - dq[v].front();
                ++Cnt[cur];
                ++bucket[cur / 300];
            }

            --rp;
        }
        while (lp < l) {
            int v = A[lp];
            int prv = dq[v].back() - dq[v].front();
            --Cnt[prv];
            --bucket[prv / 300];

            dq[v].pop_front();
            if (sz(dq[v])) {
                int cur = dq[v].back() - dq[v].front();
                ++Cnt[cur];
                ++bucket[cur / 300];
            }

            ++lp;
        }


        int ans = 0;

        for (int i = n / 300; i >= 0; i--) {
            if (bucket[i] > 0) {
                for (int j = min(n, i * 300 + 299); j >= i * 300; j--) {
                    if (Cnt[j] > 0) {
                        ans = j;
                        break;
                    }
                }
                break;
            }
        }


        res[idx] = ans;
    }


    for (int i = 0; i < Q; i++) {
        cout << res[i] << '\n';
    }

    return 0;
}