#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int main() {
    int a1, a2, a3, a4, a5, res;
    scanf("%d%d%d%d%d%d", &a1,&a2,&a3,&a4,&a5,&res);
    while (a5--) {
        a1 = (a1 > 11) ? a1 - 11 : 0;
        res++;
    }
    while (a4--) {
        int n;
        if (a2 >= 5) {
            n = 0;
            a2 -= 5;
        }
        else {
            n = (5-a2)*4;
            a2 = 0;
        }
        a1 = (a1 > n) ? a1 - n : 0;
        res++;
    }
    while (a3--) {
        if (a3 >= 3) {
            a3 -= 3;
        }
        else if (a3 == 2) {
            a3 -= 2;
            if (a2 >= 1) a2--;
            a1 = (a1 > 5) ? a1 - 5 : 0;
        }
        else if (a3 == 1) {
            a3 -= 1;
            int n = (a2 >= 3) ? 6 : (3-a2)*4 + 6;
            a2 = (a2 > 3) ? a2 - 3 : 0;
            a1 = (a1 > n) ? a1 - n : 0;
        }
        else {
            int n = (a2 >= 5) ? 7 : (5-a2)*4 + 7;
            a2 = (a2 > 5) ? a2 - 5 : 0;
            a1 = (a1 > n) ? a1 - n : 0;
        }
        res++;
    }
    while (a2--) {
        int n = (a2 >= 8) ? 0 : (8-a2)*4;
        a2 = (a2 > 8) ? a2 - 8 : 0;
        a1 = (a1 > n) ? a1 - n : 0;
        res++;
    }
    res += a1 / 36 + (a1 % 36 ? 1 : 0);
    printf("%d\n", res);
    return 0;
}