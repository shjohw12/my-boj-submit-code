#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

stack <pii> s;
int main() {
    int n;
    scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        int a;
        scanf("%d", &a);
        while (s.size() && s.top().fi < a) s.pop();
        if (s.empty()) printf("0 ");
        else printf("%d ", s.top().se);
        s.push({a, i});
    }
    return 0;
}