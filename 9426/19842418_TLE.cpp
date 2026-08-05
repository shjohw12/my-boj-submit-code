#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 25e4+5;
const int ksize = 5e3+5;

vector <int> tree[ksize*2];

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    for (int i = 0; i < k; i++) {
        int a;
        scanf(" %d", &a);
        tree[i + k].pb(a);
    }
    for (int i = k-1; i > 0; i--) {
        auto li = tree[i*2].begin(), ri = tree[i*2+1].begin();
        for (; li != tree[i*2].end() && ri != tree[i*2+1].end();) {
            if (*li < *ri) {
                tree[i].pb(*li);
                li++;
            }
            else {
                tree[i].pb(*ri);
                ri++;
            }
        }
        if (li == tree[i*2].end()) {
            for (; ri != tree[i*2+1].end(); ri++) tree[i].pb(*ri);
        }
        else {
            for (; li != tree[i*2].end(); li++) tree[i].pb(*li);
        }
    }
    ll res = 0;
    res += tree[1][(k-1)/2];
    int idx = 0;
    for (int i = k; i < n; i++) {
        int a;
        scanf(" %d", &a);
        tree[idx + k].clear();
        tree[idx + k].pb(a);
        for (int j = (idx + k) / 2; j > 0; j /= 2) {
            tree[j].clear();
            auto li = tree[j*2].begin(), ri = tree[j*2+1].begin();
            for (; li != tree[j*2].end() && ri != tree[j*2+1].end();) {
                if (*li < *ri) {
                    tree[j].pb(*li);
                    li++;
                }
                else {
                    tree[j].pb(*ri);
                    ri++;
                }
            }
            if (li == tree[j*2].end()) {
                for (; ri != tree[j*2+1].end(); ri++) tree[j].pb(*ri);
            }
            else {
                for (; li != tree[j*2].end(); li++) tree[j].pb(*li);
            }
        }
        idx++;
        if (idx == k) idx -= k;
        res += tree[1][(k-1)/2];
    }
    printf("%lld", res);
    return 0;
}