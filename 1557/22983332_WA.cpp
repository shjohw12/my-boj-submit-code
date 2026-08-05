#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 1e6;

int mindiv[N+5];
vector<int> sq, cand;
int r, mid, tmp;
bool fin;

void solve(int idx) {
    int m = 1;
    for (auto &cur : cand) {
        m *= cur;
        if (m > mid) {
            if (idx==r) fin = true;
            return;
        }
    }
    if (r & 1) tmp += mid/m;
    else tmp -= mid/m;
}

void dfs(int idx, int cnt) {
    if (cnt == r) {
        solve(idx);
        return;
    }
    for (int i=idx; i<zmrl(sq); i++) {
        cand.pb(sq[i]);
        dfs(idx+1, cnt+1);
        cand.pop_back();
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int k; cin>>k;
    for (int i=2; i<N; i+=2) mindiv[i] = 2;
    sq.pb(4);
    for (int i=3; i<N; i+=2) {
        if (mindiv[i]) continue;
        mindiv[i] = i;
        sq.pb(i*i);
        for (int j=i*i; j<N; j+=i*2) {
            if (!mindiv[j]) mindiv[j] = i;
        }
    }
    int le = k, ri = 2*k;
    while (le <= ri) {
        mid = (le+ri)/2;
        tmp = 0;
        fin = false;
        for (r=1; r<=zmrl(sq); r++) {
            cand.clear();
            dfs(0, 0);
            if (fin) break;
        }
        tmp = mid-tmp;
        if (tmp > k) ri = mid-1;
        else if (tmp < k) le = mid+1;
        else {
            bool flag = false;
            for (auto &cur : sq) {
                if (mid % cur == 0) {
                    flag = true;
                    break;
                }
            }
            if (!flag) break;
            ri = mid-1;
        }
    }
    cout << mid << '\n';
    return 0;
}