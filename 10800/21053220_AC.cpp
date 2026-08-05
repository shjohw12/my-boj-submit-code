#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

vector <int> color[N], colorsum[N];
int all[N], allsum[N];
pii ball[N];
int main() {
    int n;
    scanf("%d", &n);
    for (int i=0; i<n; i++) {
        int a, b;
        scanf("%d%d", &a,&b);
        all[i] = b;
        color[a].pb(b);
        ball[i] = {a, b};
    }
    sort(all, all+n);
    allsum[0] = all[0];
    for (int i=1; i<n; i++) {
        allsum[i] = allsum[i-1] + all[i];
    }
    for (int i=1; i<=n; i++) {
        if (!color[i].size()) continue;
        sort(color[i].begin(), color[i].end());
        colorsum[i].resize(color[i].size());
        colorsum[i][0] = color[i][0];
        for (int j=1; j<color[i].size(); j++) {
            colorsum[i][j] = colorsum[i][j-1] + color[i][j];
        }
    }
    for (int i=0; i<n; i++) {
        int Color = ball[i].fi, Size = ball[i].se;
        int idx = lower_bound(all, all+n, Size) - all;
        int val = (!idx) ? 0 : allsum[idx-1];
        idx = lower_bound(color[Color].begin(), color[Color].end(), Size) - color[Color].begin();
        val -= (!idx) ? 0 : colorsum[Color][idx-1];
        printf("%d\n", val);
    }
    return 0;
}