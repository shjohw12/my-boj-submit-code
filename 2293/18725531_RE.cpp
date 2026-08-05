#include <bits/stdc++.h>
using namespace std;
typedef pair <int, int> pii;
#define mp make_pair

int A[100];
unordered_map < int, int > m[100];
int n;

int f(int idx, int sum) {
    if (m[idx].find(sum) != m[idx].end()) return m[idx][sum];
    if (sum == 0) return m[idx][sum] = 1;
    int cur = A[idx];
    if ((sum < cur) || (idx == n)) return m[idx][sum] = 0;
    int res = 0;
    int tmp = sum;
    do {
        res += f(idx + 1, tmp);
    } while ((tmp -= cur) >= 0);
    return m[idx][sum] = res;
}

int main() {
    int k;
    scanf("%d %d", &n, &k);
    for (int i = 0; i < n; i++) scanf(" %d", A+i);
    sort(A, A+n);
    printf("%d", f(0, k));
    return 0;
}