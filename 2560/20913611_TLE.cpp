#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;
const int R = 1e3;

int A[N];
int main() {
    int a,b,d,n;
    scanf("%d%d%d%d",&a,&b,&d,&n);
    A[0] = 1;
    for (int i=0; i<=n; i++) {
        if (!A[i]) continue;
        for (int j=i+a; j<i+b && j<n; j++) {
            A[j] = (A[j]+A[i]) % R;
        }
    }
    for (int i=1; i<=n; i++) {
        A[i] = (A[i] + A[i-1]) % R;
    }
    printf("%d\n", (A[n]-A[n-d] < 0) ? A[n]-A[n-d]+R : A[n]-A[n-d]);
    return 0;
}