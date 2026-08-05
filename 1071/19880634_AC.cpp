#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 51;

int A[nsize];
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", A+i);
    sort(A, A+n);
    bool sc = false;
    int idx = -1;
    for (int i = 0; i < n-1; i++) {
        if (sc) {
            if (A[i] != A[i+1]) {
                swap(A[idx], A[i+1]);
                sc = false;
            }
        }
        else {
            if (A[i] + 1 == A[i+1]) {
                sc = true;
                idx = i+1;
            }
        }
    }
    if (sc) {
        int a, b;
        for (int i = n-2;; i--) {
            if (A[i] != A[n-1]) {
                a = i;
                break;
            }
        }
        for (int i = a-1;; i--) {
            if (A[a] != A[i]) {
                b = i;
                break;
            }
        }
        int c = n-1 - a, d = a - b;
        for (int i = 0; i <= b; i++) printf("%d ", A[i]);
        while (c--) printf("%d ", A[n-1]);
        while (d--) printf("%d ", A[n-1]-1);
    }
    else {
        for (int i = 0; i < n; i++) printf("%d ", A[i]);
    }
    return 0;
}