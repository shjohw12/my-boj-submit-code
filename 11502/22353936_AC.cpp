#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int n, mindiv[1005], cand[3];
vector<int> pr;
bool flag;

void repcomb(int idx, int cnt) {
    if (cnt == 3) {
        if (cand[0] + cand[1] + cand[2] == n) flag = true;
        return;
    }
    for (int i=idx; i<pr.size(); i++) {
        cand[cnt] = pr[i];
        repcomb(idx, cnt+1);
        if (flag) return;
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    for (int i=2; i<1000; i+=2) mindiv[i] = 2;
    pr.pb(2);
    for (int i=3; i<1000; i+=2) {
        if (mindiv[i]) continue;
        mindiv[i] = i;
        pr.pb(i);
        for (int j=i*i; j<1000; j+=i*2) {
            mindiv[j] = i;
        }
    }
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n;
        flag = false;
        repcomb(0, 0);
        cout << cand[0] << ' ' << cand[1] << ' ' << cand[2] << '\n';
    }
    return 0;
}