#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e4+5;

int A[N];
vector <int> v;
int main() {
    int n, k;
    scanf("%d%d", &n, &k);
    A[0] = 1;
    v.pb(0);
    for (int i = 0; i < n; i++) {
        int cur;
        scanf("%d", &cur);
        int tmp[N];
        memset(tmp, 0, sizeof(int)*(k+1));
        vector <int> tv;
        for (int a : v) {
            int sum = a+cur;
            while (sum <= k) {
                if (!tmp[sum]) tv.pb(sum);
                tmp[sum] += A[a];
                sum += cur;
            }
        }
        for (int t : tv) {
            if (!A[t]) v.pb(t);
            A[t] += tmp[t];
        }
    }
    printf("%d\n", A[k]);
    return 0;
}