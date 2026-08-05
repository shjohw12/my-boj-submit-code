#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e5+5;

struct tdata {
    int po, ne, zero;
};
tdata operator+(tdata d1, tdata d2) {
    return {d1.po + d2.po, d1.ne + d2.ne, d1.zero + d2.zero};
}
int A[nsize];
tdata tree[nsize*4];

tdata init(int node, int start, int end) {
    if (start == end) {
        if (A[start] > 0) return tree[node] = {1, 0, 0};
        else if (A[start] < 0) return tree[node] = {0, 1, 0};
        else return tree[node] = {0, 0, 1};
    }
    return tree[node] = init(node*2, start, (start+end)/2) +
    init(node*2+1, (start+end)/2+1, end);
}

void update(int node, int start, int end, int idx, int v) {
    if (v <= 2) {
        tree[node].po--;
        if (v < 2) tree[node].zero++;
        else tree[node].ne++;
    }
    else if (v <= 4) {
        tree[node].zero--;
        if (v < 4) tree[node].po++;
        else tree[node].ne++;
    }
    else {
        tree[node].ne--;
        if (v < 6) tree[node].po++;
        else tree[node].zero++;
    }
    if (start == end) return;
    if (idx <= (start+end)/2) update(node*2, start, (start+end)/2, idx, v);
    else update(node*2+1, (start+end)/2+1, end, idx, v);
}

int query(int node, int start, int end, int left, int right) {
    if (left > end || right < start) return 1;
    if (left <= start && end <= right) {
        if (tree[node].zero > 0) return 0;
        if (tree[node].ne & 1) return -1;
        return 1;
    }
    return query(node*2, start, (start+end)/2, left, right) *
    query(node*2+1, (start+end)/2+1, end, left, right);
}

int main() {
    int n, k;
    while (scanf("%d %d", &n, &k) != EOF) {
        for (int i = 1; i <= n; i++) {
            scanf(" %d", A+i);
        }
        init(1, 1, n);
        while (k--) {
            char ch;
            scanf(" %c", &ch);
            if (ch < 'P') {
                int i, v;
                scanf(" %d %d", &i, &v);
                if (A[i] > 0) {
                    if (v == 0) {
                        update(1, 1, n, i, 1);
                    }
                    else if (v < 0) {
                        update(1, 1, n, i, 2);
                    }
                }
                else if (A[i] == 0) {
                    if (v > 0) {
                        update(1, 1, n, i, 3);
                    }
                    else if (v < 0) {
                        update(1, 1, n, i, 4);
                    }
                }
                else {
                    if (v > 0) {
                        update(1, 1, n, i, 5);
                    }
                    else if (v == 0) {
                        update(1, 1, n, i, 6);
                    }
                }
                A[i] = v;
            }
            else {
                int i, j;
                scanf(" %d %d", &i, &j);
                int q = query(1, 1, n, i, j);
                if (q > 0) putchar('+');
                else if (q < 0) putchar('-');
                else putchar('0');
            }
        }
        printf("\n");
        getchar();
    }
    return 0;
}