#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e6;


bool broken[10];

int check(int a) {
    if (a == 0 && (!broken[0])) return 1;
    int i = 0;
    while (a > 0) {
        if (broken[a % 10]) return 0;
        a /= 10;
        i++;
    }
    return i;
}

int main() {
    int n;
    scanf("%d", &n);
    int m;
    scanf("%d", &m);
    while (m--) {
        int a;
        scanf("%d", &a);
        broken[a] = true;
    }
    int res = abs(n - 100);
    for (int i = 0; i < nmax; i++) {
        int a = check(i);
        if (!a) continue;
        res = min(res, abs(n - i) + a);
    }
    printf("%d", res);
    return 0;
}