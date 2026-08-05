#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e5+5;

int tree[nsize*2];

int main() {
    int g, p;
    scanf("%d%d", &g, &p);
    for (int i = 0; i < g; i++) {
        tree[g+i] = i+1;
    }
    for (int i = g-1; i > 0; i--) {
        tree[i] = max(tree[i*2], tree[i*2+1]);
    }
    for (int i = 0; i < p; i++) {
        int a;
        scanf("%d", &a);
        int ret = -1;
        for (int left = g, right = a + g - 1; left <= right; left /= 2, right /= 2) {
            if (left & 1) ret = max(ret, tree[left++]);
            if (!(right & 1)) ret = max(ret, tree[right--]);
        }
        if (ret < 0) {
            printf("%d", i);
            return 0;
        }
        tree[ret + g - 1] = -1;
        for (int m = (ret + g - 1) / 2; m > 0; m /= 2) {
            tree[m] = max(tree[m*2], tree[m*2+1]);
            if (tree[m] > ret) break;
        }
    }
    printf("%d", p);
    return 0;
}