#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 1e5;

int mindiv[N+5];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int s,f,m; cin>>s>>f>>m;
    for (int i=2; i<=m; i+=2) mindiv[i] = 2;
    for (int i=3; i<=m; i+=2) {
        if (mindiv[i]) continue;
        mindiv[i] = i;
        for (int j=i*i; j<=m; j+=i*2) {
            if (!mindiv[j]) mindiv[j] = i;
        }
    }

    int res = 1;

    for (int i=2; i<=m; i++) {
        int cur = i;
        bool flag = true;

        while (cur>1 && flag) {
            int d = mindiv[cur];
            int cnt = 0;

            while (mindiv[cur] == d) {
                cur /= d;
                cnt++;
            }

            for (int j=d; j<=s+f && cnt; j*=d) {
                cnt += -(s+f)/j + s/j + f/j;
            }

            if (cnt) flag = false;
        }

        if (flag) res = i;
    }

    cout << res << '\n';

    return 0;
}