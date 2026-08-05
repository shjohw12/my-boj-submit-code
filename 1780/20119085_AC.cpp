#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 3*3*3*3*3*3*3+5;

int a, b, c;
int A[nmax][nmax];

int f(int r1, int c1, int r2, int c2) {
    if (r1 == r2) return A[r1][c1];
    int l = (r2-r1+1)/3;
    int t[4] = {0,0,0,0};
    t[f(r1, c1, r1+l-1, c1+l-1)+1]++;
    t[f(r1+l, c1, r1+2*l-1, c1+l-1)+1]++;
    t[f(r1+2*l, c1, r2, c1+l-1)+1]++;

    t[f(r1, c1+l, r1+l-1, c1+2*l-1)+1]++;
    t[f(r1+l, c1+l, r1+2*l-1, c1+2*l-1)+1]++;
    t[f(r1+2*l, c1+l, r2, c1+2*l-1)+1]++;

    t[f(r1, c1+2*l, r1+l-1, c2)+1]++;
    t[f(r1+l, c1+2*l, r1+2*l-1, c2)+1]++;
    t[f(r1+2*l, c1+2*l, r2, c2)+1]++;

    if (t[0] == 9) {
        return -1;
    }
    else if (t[1] == 9) {
        return 0;
    }
    else if (t[2] == 9) {
        return 1;
    }
    else {
        a += t[0], b += t[1], c += t[2];
        return 2;
    }
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) scanf("%d", &A[i][j]);
    }
    int res = f(0, 0, n-1, n-1);
    if (res == -1) a++;
    else if (res == 0) b++;
    else if (res == 1) c++;
    printf("%d\n%d\n%d", a,b,c);
    return 0;
}