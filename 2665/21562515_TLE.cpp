#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int n, res = 2500;
bool A[55][55];

void f(int r, int c, int cnt) {
    if (cnt >= res) return;
    if (r==n && c==n) {
        res = cnt;
        return;
    }
    if (r<n) {
        if (!(A[r+1][c] && cnt+1 >= res)) f(r+1, c, A[r+1][c]?cnt+1:cnt);
    }
    if (c<n) {
        if (!(A[r][c+1] && cnt+1 >= res)) f(r, c+1, A[r][c+1]?cnt+1:cnt);
    }
}

int main() {
    scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        getchar();
        for (int j=1; j<=n; j++) {
            if (getchar() == '0') A[i][j] = 1;
        }
    }
    f(1, 1, 0);
    printf("%d\n", res);
    return 0;
}