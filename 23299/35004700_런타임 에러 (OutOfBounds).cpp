#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


int n, W;
array<int, 6> Q;
array<int, 6> P[505];

vector<int> zip;
int S[505];
int E[505];

int T[505 * 2];


vector<int> tree[505 * 4];

vector<vector<int>> dp;


int res = 0;



void add(int nidx, int st, int en, int le, int ri, int x) {
    if (en < le || st > ri || le > ri) {
        return;
    }

    if (le <= st && en <= ri) {
        tree[nidx].push_back(x);
        return;
    }

    int mid = (st + en) / 2;

    add(nidx * 2, st, mid, le, ri, x);
    add(nidx * 2 + 1, mid + 1, en, le, ri, x);
}


void solve(int nidx, int st, int en) {
    for (auto x : tree[nidx]) {
        auto dp_nxt = dp.back();

        for (int i = 0; i < W; i++) {
            for (int j = 0; j < 6; j++) {
                if (i + Q[j] <= W) {
                    dp_nxt[i + Q[j]] = max(dp_nxt[i + Q[j]], dp.back()[i] + P[x][j]);
                }
            }
        }

        dp.push_back(dp_nxt);
    }


    if (st == en) {
        res += T[st] * dp.back()[W];
    }
    else {
        int mid = (st + en) / 2;
        solve(nidx * 2, st, mid);
        solve(nidx * 2 + 1, mid + 1, en);
    }


    for (auto x : tree[nidx]) {
        dp.pop_back();
    }
}





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    cin >> n >> W;
    for (int i = 0; i < 6; i++) {
        cin >> Q[i];
    }
    reverse(all(Q));

    for (int i = 1; i <= n; i++) {
        cin >> S[i] >> E[i];
        zip.push_back(S[i]);
        zip.push_back(E[i]);

        for (int j = 0; j < 6; j++) {
            cin >> P[i][j];
        }
        reverse(all(P[i]));
    }

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());


    for (int i = 1; i < sz(zip); i++) {
        T[i] = zip[i] - zip[i - 1];
    }

    for (int i = 1; i <= n; i++) {
        S[i] = upper_bound(all(zip), S[i]) - zip.begin();
        E[i] = lower_bound(all(zip), E[i]) - zip.begin();
        add(1, 1, sz(zip) - 1, S[i], E[i], i);
    }


    dp.push_back(vector<int>(W + 1, 0));

    solve(1, 1, sz(zip) - 1);


    cout << res << '\n';








    return 0;
}