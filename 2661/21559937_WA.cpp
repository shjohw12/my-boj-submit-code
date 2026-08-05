#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

string dp[3];
int main() {
    dp[0] = "1", dp[1] = "2", dp[2] = "3";
    int n; scanf("%d", &n);
    for (int i=2; i<=n; i++) {
        string tmp[3] = {dp[0], dp[1], dp[2]}, next[3];
        sort(tmp, tmp+3);
        bool flag[3] = {false, false, false};
        for (int i=0; i<3; i++) {
            for (int j=0; j<3; j++) {
                if (flag[j]) continue;
                string cur = tmp[i];
                cur.pb(j+'1');
                bool did = true;
                for (int k=1; k<=cur.size()/2; k++) {
                    if (cur.substr(cur.size()-2*k, k) == cur.substr(cur.size()-k, k)) {
                        did = false;
                        break;
                    }
                }
                if (did) {
                    flag[j] = true;
                    next[j] = cur;
                }
            }
        }
        dp[0] = next[0], dp[1] = next[1], dp[2] = next[2];
    }
    cout << min(dp[0], min(dp[1], dp[2]));
    return 0;
}