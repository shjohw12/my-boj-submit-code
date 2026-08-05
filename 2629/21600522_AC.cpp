#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6, bias = 15000;

bitset <N> bs;
set <int> s;
int main() {
    int n; scanf("%d", &n);
    s.insert(0);
    while (n--) {
        int a; scanf("%d", &a);
        set <int> tmp;
        for (int i : s) {
            tmp.insert(i+a);
            bs[i+a+bias] = true;
            tmp.insert(i-a);
            bs[i-a+bias] = true;
        }
        for (int i : tmp) s.insert(i);
    }
    int q; scanf("%d", &q);
    while (q--) {
        int a; scanf("%d", &a);
        printf("%s ", bs[a+bias] ? "Y" : "N");
    }
    return 0;
}