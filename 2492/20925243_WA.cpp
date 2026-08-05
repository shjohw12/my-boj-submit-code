#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 105;
const int inf = 1e6;

pii A[N];
pii tree[N*2];
int main() {
    int n, m, t, k;
    scanf("%d%d%d%d", &n,&m,&t,&k);
    for (int i=0; i<t; i++) {
        int a,b;
        scanf("%d%d", &a,&b);
        A[i] = {a,b};
    }
    sort(A, A+t);
    for (int i=0; i<t; i++) {
        tree[t+i] = {A[i].se, A[i].se};
    }
    for (int i=t-1; i>0; i--) {
        tree[i] = {min(tree[i*2].fi, tree[i*2+1].fi),
        max(tree[i*2].se, tree[i*2+1].se)};
    }
    int le = 1, ri = t, res, resx, resy;
    while (le <= ri) {
        int mid = (le+ri)/2;
        for (int i=0; i+mid<=t; i++) {
            // i ~ i+mid-1
            int xmin = A[i].fi, xmax = A[i+mid-1].fi;
            int ymin = inf, ymax = 0;
            for (int left = i+t, right = i+mid+t-1; left <= right; left >>= 1, right >>= 1) {
                if (left & 1) {
                    ymin = min(ymin, tree[left].fi);
                    ymax = max(ymax, tree[left++].se);
                }
                if (!(right & 1)) {
                    ymin = min(ymin, tree[right].fi);
                    ymax = max(ymax, tree[right--].se);
                }
            }
            if (xmin + k > n || ymin + k > m) {
                xmin = max(0, xmax-k);
                ymin = max(0, ymax-k);
            }
            if (xmax - xmin <= k && ymax - ymin <= k) {
                le = mid+1;
                res = mid;
                resx = xmin, resy = ymin+k;
                break;
            }
        }
        if (le <= mid) ri = mid-1;
    }
    printf("%d %d\n%d", resx, resy, res);
    return 0;
}