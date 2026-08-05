#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 25e4+5;

vector <unsigned short> tree[nsize*4];
unsigned short A[nsize];
vector <unsigned short> res;

void init(int node, int start, int end) {
    if (start == end) {
        tree[node].pb(A[start]);
        return;
    }
    init(node*2, start, (start+end)/2);
    init(node*2+1, (start+end)/2+1, end);
    auto li = tree[node*2].begin();
    auto ri = tree[node*2+1].begin();
    for (; li != tree[node*2].end() && ri != tree[node*2+1].end(); ) {
        if (*li < *ri) {
            tree[node].pb(*li);
            li++;
        }
        else {
            tree[node].pb(*ri);
            ri++;
        }
    }
    if (li == tree[node*2].end()) {
        for (; ri != tree[node*2+1].end(); ri++) tree[node].pb(*ri);
    }
    else {
        for (; li != tree[node*2].end(); li++) tree[node].pb(*li);
    }
}

void query(int node, int start, int end, int left, int right) {
    if (start > right || end < left) return;
    if (left <= start && end <= right) {
        vector <unsigned short> tmp;
        auto li = res.begin();
        auto ri = tree[node].begin();
        for (; li != res.end() && ri != tree[node].end(); ) {
            if (*li < *ri) {
                tmp.pb(*li);
                li++;
            }
            else {
                tmp.pb(*ri);
                ri++;
            }
        }
        if (li == res.end()) {
            for (; ri != tree[node].end(); ri++) tmp.pb(*ri);
        }
        else {
            for (; li != res.end(); li++) tmp.pb(*li);
        }
        res = tmp;
        return;
    }
    query(node*2, start, (start+end)/2, left, right);
    query(node*2+1, (start+end)/2+1, end, left, right);
}

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    for (int i = 1; i <= n; i++) scanf(" %hu", A+i);
    init(1, 1, n);
    ll h = 0;
    int x = (k-1)/2;
    for (int i = 1; i <= n-k+1; i++) {
        res.clear();
        query(1, 1, n, i, i+k-1);
        h += res[x];
    }
    printf("%lld", h);
    return 0;
}