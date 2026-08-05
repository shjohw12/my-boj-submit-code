#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Abs(x) ( ((x) < 0) ? (-(x)) : (x) )
#define Min(x, y) ( ((x) < (y)) ? (x) : (y) )
#define Max(x, y) ( ((x) > (y)) ? (x) : (y) )
#define Swap(x, y) { \
    int Tmp = x; \
    x = y; \
    y = Tmp; \
}
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <int, ll> pil;
typedef pair <ll, int> pli;
const int Size = 2e4+1;

int A[Size];
int main() {
    int n;
    scanf("%d", &n);
    int a;
    scanf(" %d", &a);
    printf("%d\n", a);
    a += 10000;
    A[a] = 1;
    int idx = a;
    int num = 1;
    for (int i = 1; i < n; i++) {
        scanf(" %d", &a);
        a += 10000;
        A[a]++;
        if (i % 2) {
            if (idx > a) {
                if (num > 1) num--;
                else {
                    while (--idx) {
                        if (A[idx] > 0) {
                            num = A[idx];
                            break;
                        }
                    }
                }
            }
        }
        else {
            if (idx == a) num++;
            else if (idx < a) {
                if (num < A[idx]) num++;
                else {
                    while (++idx) {
                        if (A[idx] > 0) {
                            num = 1;
                            break;
                        }
                    }
                }
            }
        }
        printf("%d\n", idx - 10000);
    }
    return 0;
}