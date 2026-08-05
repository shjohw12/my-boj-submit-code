#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Abs(x) ( ((x) < 0) ? (-(x)) : (x) )
#define Min(x, y) ( ((x) < (y)) ? (x) : (y) )
#define Max(x, y) ( ((x) > (y)) ? (x) : (y) )
#define Swap(x, y, type) { \
    type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
const int Size = 1e5+1;
const int INF = 1e9+1;

int A[Size];
int Tree[Size*4];

int init(int node, int start, int end) {
    if (start == end) return Tree[node] = A[start];
    int half = (start + end) / 2;
    return Tree[node] = Min(init(node * 2, start, half),
    init(node * 2 + 1, half + 1, end));
}

int solve(int node, int start, int end, int left, int right) {
    if (right < start || left > end) return INF;
    if (left <= start && end <= right) return Tree[node];
    int half = (start + end) / 2;
    return Min(solve(node * 2, start, half, left, right),
    solve(node * 2 + 1, half + 1, end, left, right));
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) scanf(" %d", A+i);
    init(1, 1, n);
    while (m--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        printf("%d\n", solve(1, 1, n, a, b));
    }
    return 0;
}