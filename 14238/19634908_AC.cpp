#include <bits/stdc++.h>
using namespace std;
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
const int nsize = 51;

int dp[nsize][nsize][nsize][2][2][2];

void f(int a, int b, int c, bool pb, bool pc, bool ppc, string s) {
    if (a + b + c == 0) {
        cout << s;
        exit(0);
    }
    if (dp[a][b][c][pb][pc][ppc]) return;
    if (a > 0) f(a - 1, b, c, false, false, pc, s + "A");
    if (b > 0 && (!pb)) f(a, b - 1, c, true, false, pc, s + "B");
    if (c > 0 && (!pc) && (!ppc)) f(a, b, c - 1, false, true, pc, s + "C");
    dp[a][b][c][pb][pc][ppc] = true;
}

int main() {
    char ch;
    int a = 0, b = 0, c = 0;
    while ((ch = getchar()) != '\n') {
        if (ch == 'A') a++;
        else if (ch == 'B') b++;
        else c++;
    }
    f(a, b, c, false, false, false, "");
    printf("-1");
    return 0;
}