#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Swap(x, y, Type) { \
    Type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 31;
const int ksize = 466;

int n;
bool dp[nsize][nsize][nsize][ksize];

void f(int rem, int remk, int anum, int bnum, string s) {
    if (remk < 0) return;
    if (remk == 0) {
        while (rem--) s += "A";
        cout << s;
        exit(0);
    }
    if (rem == 0) return;
    if (dp[rem][anum][bnum][remk]) return;
    f(rem - 1, remk, anum + 1, bnum, s + "A");
    f(rem - 1, remk - anum, anum, bnum + 1, s + "B");
    f(rem - 1, remk - anum - bnum, anum, bnum, s + "C");
    dp[rem][anum][bnum][remk] = true;
}

int main() {
    int k;
    scanf("%d %d", &n, &k);
    f(n, k, 0, 0, "");
    printf("-1");
    return 0;
}