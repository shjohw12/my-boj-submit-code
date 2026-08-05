#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e5+5;

map <int, int> m;
int main() {
    int n;
    scanf("%d", &n);
    int i, sum = 1;
    m[1] = 1, m[2] = 2;
    for (i = 2; sum < n; i++) {
        auto mp = m.lower_bound(i);
        if (mp->first == i) {
            sum += mp->second;
            mp--;
            m.erase(mp);
        }
        else {
            mp--;
            sum += mp->second;
        }
        m[sum+1] = i+1;
    }
    printf("%d\n", i-1);
    return 0;
}