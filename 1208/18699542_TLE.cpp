#include <bits/stdc++.h>
using namespace std;

int n, s, lim;
int A[40];
map <int, int> l;
map <int, int> r;
bool ll;

void f(int idx, int sum) {
    if (idx == lim) {
        if (ll) {
            if (l.find(sum) == l.end()) l[sum] = 1;
            else l[sum]++;
        }
        else {
            if (r.find(sum) == r.end()) r[sum] = 1;
            else r[sum]++;
        }
        return;
    }
    f(idx + 1, sum + A[idx]);
    f(idx + 1, sum);
}

int main() {
    scanf("%d %d", &n, &s);
    for (int i = 0; i < n; i++) scanf(" %d", A+i);
    lim = n / 2;
    ll = true;
    f(0, 0);
    lim = n;
    ll = false;
    f(n / 2, 0);
    int res = 0;
    map <int, int>::iterator iter;
    for (iter = l.begin(); iter != l.end(); iter++) {
        int v = iter -> first;
        if (r.find(s - v) != r.end()) res += (iter -> second) * r[s - v];
    }
    if (s == 0) res--;
    printf("%d", res);
    return 0;
}