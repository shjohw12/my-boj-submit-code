#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int n,k;
int res;
set<char> s;
vector<char> v;
string A[55];

void f(int idx, int cnt) {
    if (cnt == k) {
        int cnt = 0;
        for (int i=1; i<=n; i++) {
            bool flag = true;
            for (auto &cur : A[i]) {
                if (cur=='a'||cur=='n'||cur=='t'||cur=='i'||cur=='c') continue;
                if (!s.count(cur)) {
                    flag = false;
                    break;
                }
            }
            if (flag) cnt++;
        }
        res = max(res, cnt);
        return;
    }
    for (int i=idx; i<21; i++) {
        s.insert(v[i]);
        f(i+1, cnt+1);
        s.erase(v[i]);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n>>k;
    if (k < 5) {
        cout << 0 << '\n';
        return 0;
    }
    k-=5;
    for (int i=0; i<26; i++) {
        char cur = 'a'+i;
        if (cur=='a'||cur=='n'||cur=='t'||cur=='i'||cur=='c') continue;
        v.pb(cur);
    }
    for (int i=1; i<=n; i++) cin>>A[i];
    f(0, 0);
    cout << res << '\n';
    return 0;
}