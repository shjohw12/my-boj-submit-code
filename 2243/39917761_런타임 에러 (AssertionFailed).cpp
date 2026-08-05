#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e6;
const int inf = 1e9+5;

int tree[nsize*4];

void update(int node, int start, int end, int idx, int val) {
    tree[node] += val;
    if (start == end) return;
    if (idx <= (start+end)/2) update(node*2, start, (start+end)/2, idx, val);
    else update(node*2+1, (start+end)/2+1, end, idx, val);
}

int query(int node, int start, int end, int p) {
    if (start == end) return start;
    int l = tree[node*2];
    if (l >= p) return query(node*2, start, (start+end)/2, p);
    else return query(node*2+1, (start+end)/2+1, end, p - l);
}

int main() {
    int n;
    scanf("%d", &n);
    while (n--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        if (a > 1) {
            assert(b != 1'000'000);
            int c;
            scanf(" %d", &c);
            update(1, 1, nsize, b, c);
        }
        else {
            int res = query(1, 1, nsize, b);
            printf("%d\n", res);
            update(1, 1, nsize, res, -1);
        }
    }
    return 0;
}