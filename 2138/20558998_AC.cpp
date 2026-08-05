#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e5+5;
const int inf = 1e9;

int n;
bool A[nmax], B[nmax];

int f(int i, int val, bool cur, bool prev) {
    if (i == n-1) {
        if (A[i] == B[i]) {
            if (cur && prev) return val;
            if ((!cur) && (!prev)) return val;
            return inf;
        }
        else {
            if (cur && (!prev)) return val;
            if ((!cur) && prev) return val;
            return inf;
        }
    }
    if (A[i] == B[i]) {
        if (cur) {
            if (prev) {
                return f(i+1, val, false, cur);
            }
            else {
                return f(i+1, val+1, true, cur);
            }
        }
        else {
            if (prev) {
                return f(i+1, val+1, true, cur);
            }
            else {
                return f(i+1, val, false, cur);
            }
        }
    }
    else {
        if (cur) {
            if (prev) {
                return f(i+1, val+1, true, cur);
            }
            else {
                return f(i+1, val, false, cur);
            }
        }
        else {
            if (prev) {
                return f(i+1, val, false, cur);
            }
            else {
                return f(i+1, val+1, true, cur);
            }
        }
    }
}

int main() {
    scanf("%d", &n);
    getchar();
    for (int i = 0; i < n; i++) A[i] = getchar() - '0';
    getchar();
    for (int i = 0; i < n; i++) B[i] = getchar() - '0';
    if (n == 1) {
        printf("%d", (A[0] == B[0]) ? 0 : 1);
        return 0;
    }
    int res = inf;
    if (A[0] == B[0]) res = min(f(1, 0, false, false), f(1, 2, true, true));
    else res = min(f(1, 1, true, false), f(1, 1, false, true));
    printf("%d", (res == inf) ? -1 : res);
    return 0;
}