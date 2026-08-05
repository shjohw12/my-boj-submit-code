#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

int n, m;
int A[nmax];
priority_queue < int, vector <int>, greater <int> > pq;

void f(int left, int right) {
    if (right - left == 1) return;
    int sum = A[left] + A[right];
    int idx = lower_bound(A, A+n, sum / 2) - A;
    if (sum & 1 || right - left == 2) {
        pq.push(idx - left);
        f(left, idx);
        pq.push(right - idx);
        f(idx, right);
    }
    else {
        if (min(A[idx] - A[left], A[right] - A[idx]) <
        min(A[idx-1] - A[left], A[right] - A[idx])) {
            pq.push(idx-1 - left);
            f(left, idx-1);
            pq.push(right - idx-1);
            f(idx-1, right);
        }
        else {
            pq.push(idx - left);
            f(left, idx);
            pq.push(right - idx);
            f(idx, right);
        }
    }
}

int main() {
    scanf("%d%d", &n,&m);
    for (int i = 0; i < n; i++) scanf("%d", A+i);
    sort(A, A+n);
    pq.push(A[n-1] - A[0]);
    f(0, n-1);
    while (pq.size() >= m) pq.pop();
    printf("%d", pq.top());
    return 0;
}