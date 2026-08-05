#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int inf = 405;

int n;
bool A[25][25];
bool B[25][25];
int res = inf;

void f(int col, bool flip) {
    for (int i = 0; i < n; i++) {
        B[i][col] = A[i][col] ^ flip;
    }
    if (col == n-1) {
        int sum = 0;
        for (int i = 0; i < n; i++) {
            int cur = 0;
            for (int j = 0; j < n; j++) {
                if (B[i][j]) cur++;
            }
            sum += min(cur, n-cur);
        }
        res = min(res, sum);
    }
    else {
        f(col+1, true);
        f(col+1, false);
    }
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        getchar();
        for (int j = 0; j < n; j++) {
            A[i][j] = (getchar() == 'H') ? true : false;
        }
    }
    f(0, true);
    f(0, false);
    printf("%d", res);
    return 0;
}