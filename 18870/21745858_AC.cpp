#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2005;

vector <int> idx, val;
int main() {
    int n; scanf("%d", &n);
    for (int i=0; i<n; i++) {
        int a; scanf("%d", &a);
        idx.pb(a); val.pb(a);
    }
    sort(idx.begin(), idx.end());
    idx.erase(unique(idx.begin(), idx.end()), idx.end());
    for (int i=0; i<n; i++) {
        printf("%d ", lower_bound(idx.begin(), idx.end(), val[i]) - idx.begin());
    }
    return 0;
}