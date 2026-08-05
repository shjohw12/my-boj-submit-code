#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;

int fib[45];
int main() {
    int n,k; scanf("%d%d", &n,&k);
    fib[0] = fib[1] = 1;
    for (int i=2; i<=n; i++) fib[i] = fib[i-1]+fib[i-2];
    int res = fib[k-1] * fib[n-k], tmp = 0;
    for (int i=1; i<k; i++) {
        for (int j=1; j<k; j++) {
            if (i==j) {
                tmp += fib[i-1] * fib[k-i-1];
            }
            else if (i<j) {
                // i-1
                if (i>1) tmp += fib[k-j-1]*fib[i-1];
                // i+1
                tmp += fib[k-j-1]*fib[j-i-1];
            }
            else {
                // i-1
                tmp += fib[j-1]*fib[k-i-1];
                // i+1
                if (i<k-1) tmp += fib[j-1]*fib[i-j-1];
            }
        }
    }
    res += tmp*fib[n-k]; tmp = 0;
    for (int i=k+1; i<=n; i++) {
        for (int j=k+1; j<=n; j++) {
            if (i==j) {
                tmp += fib[i-k-1] * fib[n-i];
            }
            else if (i<j) {
                // i-1
                if (i>k+1) tmp += fib[n-j]*fib[i-k-1];
                // i+1
                tmp += fib[n-j]*fib[j-i-1];
            }
            else {
                // i-1
                tmp += fib[j-k-1]*fib[n-i];
                // i+1
                if (i<n) tmp += fib[j-k-1]*fib[i-j-1];
            }
        }
    }
    res += tmp*fib[k-1];
    printf("%d\n", res);
    return 0;
}