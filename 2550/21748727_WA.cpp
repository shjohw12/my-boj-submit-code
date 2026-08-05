#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 4e5+5;

int A[10005], rev[10005], seq[10005], par[10005];
vector <int> v;
int main() {
    int n; scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        int a; scanf("%d", &a);
        A[a] = i;
        rev[i] = a;
    }
    for (int i=1; i<=n; i++) {
        int a; scanf("%d", &a);
        seq[i] = A[a];
    }
    v.pb(0);
    v.pb(seq[1]);
    for (int i=2; i<=n; i++) {
        int idx = lower_bound(v.begin(), v.end(), seq[i]) - v.begin();
        if (idx == v.size()) {
            par[seq[i]] = v.back();
            v.pb(seq[i]);
        }
        else {
            par[seq[i]] = v[idx-1];
            v[idx] = seq[i];
        }
    }
    set <int> s;
    s.insert(v.back());
    while (1) {
        int next = par[*s.begin()];
        if (!next) break;
        s.insert(next);
    }
    printf("%d\n", s.size());
    for (int a : s) printf("%d ", a);
    set <int> res;
    for (int i=1; i<=n; i++) {
        if (s.count(i)) res.insert(rev[i]);
    }
    for (int a : res) printf("%d ", a);
    return 0;
}