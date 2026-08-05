#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define ABS(x) ( ((x) >= 0) ? (x) : (-(x)) )
#define MIN(x, y) ( ((x) < (y)) ? (x) : (y) )
#define MAX(x, y) ( ((x) > (y)) ? (x) : (y) )
#define SWAP(x, y) { \
    int ttmp = x; \
    x = y; \
    y = ttmp; \
}
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <int, ll> pil;
typedef pair <ll, int> pli;

int A[100001];
set <int> s;

int find(int k) {
    if (A[k] == k) return k;
    return A[k] = find(A[k]);
}

void uni(int x, int y) {
    x = find(x);
    y = find(y);
    A[y] = x;
}

int main() {
    int TC;
    scanf("%d", &TC);
    while (TC--) {
        int n, m;
        scanf(" %d %d", &n, &m);
        for (int i = 1; i <= n; i++) A[i] = i;
        while (m--) {
            int x, y;
            scanf(" %d %d", &x, &y);
            uni(x, y);
        }
        for (int i = 1; i <= n; i++) s.insert(A[i]);
        printf("%d\n", s.size());
        s.clear();
    }
    return 0;
}