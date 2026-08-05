#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

int A[10];
int main() {
    char ch;
    int a = 0;
    bool allzero = true;
    while ((ch = getchar()) != '\n') {
        if (ch > '0') allzero = false;
        A[ch - '0']++;
        a += ch - '0';
    }
    if (!A[0] || allzero || (a % 3 > 0)) {
        printf("-1");
        return 0;
    }
    for (int i = 9; i >= 0; i--) {
        while (A[i]--) printf("%d", i);
    }
    return 0;
}