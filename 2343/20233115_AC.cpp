#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e5+5;

int A[nmax];
int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    int l = 1, r = 1e9;
    for (int i = 0; i < n; i++) {
        int a;
        scanf("%d", &a);
        A[i] = a;
    }
    while (l < r) {
        int mid = (l+r)/2;
        int curnum = 0, cursum = 0;
        for (int i = 0; i < n; i++) {
            if (cursum + A[i] > mid) {
                curnum++;
                cursum = A[i];
                if (cursum > mid) break;
            }
            else cursum += A[i];
        }
        if (cursum <= mid) curnum++;
        else {
            l = mid + 1;
            continue;
        }
        if (curnum > m) l = mid + 1;
        else r = mid;
    }
    printf("%d", l);
    return 0;
}