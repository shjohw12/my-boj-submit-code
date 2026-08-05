#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 5e5;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    map<int, int> M;
    M[0] = 1;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        M[a]++;
    }
    set<int> S;
    S.insert(0);
    vector<int> Cnt(N+5, 0);
    Cnt[0] = M[0];
    auto it = M.begin();
    it++;
    while (it != M.end()) {
        set<int> T;
        vector<int> tmpcnt(N+5, 0);
        for (auto &cur : S) {
            for (int i=1; i<=it->se; i++) {
                tmpcnt[cur+it->fi*i] += Cnt[cur];
                T.insert(cur+it->fi*i);
            }
        }
        for (auto &cur : T) {
            Cnt[cur] += tmpcnt[cur];
            S.insert(cur);
        }
        it++;
    }

    int res = Cnt[2];

    vector<bool> flag(N+5, false);
    for (int i=3; i<=N; i+=2) {
        if (flag[i]) continue;
        res += Cnt[i];
        for (int j=i*i; j<=N; j+=i*2) flag[j] = true;
    }

    cout << res << '\n';

    return 0;
}