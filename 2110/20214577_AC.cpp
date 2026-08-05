#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

int A[nmax];
int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    for (int i = 0; i < n; i++) scanf("%d", A+i);
    sort(A, A+n);
    int left = 1, right = A[n-1] - A[0];
    while (left < right) {
        int mid = (left + right) / 2;
        bool fin = (left == mid) ? true : false;
        int cur = A[0], num = 1;
        int idx = lower_bound(A, A+n, cur+mid) - A;
        while (1) {
            int idx = lower_bound(A, A+n, cur+mid) - A;
            if (idx == n) break;
            cur = A[idx], num++;
        }
        if (num < m) {
            right = mid - 1;
        }
        else {
            left = mid;
        }
        if (fin && left < right) {
            cur = A[0], num = 1;
            while (1) {
                idx = lower_bound(A, A+n, cur+right) - A;
                if (idx == n) break;
                cur = A[idx], num++;
            }
            printf("%d", (num >= m) ? right : left);
            return 0;
        }
    }
    printf("%d", left);
    return 0;
}