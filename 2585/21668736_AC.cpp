#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <double, int> pdi;
typedef pair <ll, ll> pll;
const int N = 1e6+5;

double d(pii p1, pii p2) {
    p1.fi -= p2.fi, p1.se -= p2.se;
    return sqrt(p1.fi*p1.fi + p1.se*p1.se);
}

pii A[1005];
vector <pdi> dist[1005];
int inq[1005];
int main() {
    int n,k; scanf("%d%d", &n, &k);
    for (int i=1; i<=n; i++) {
        int a,b; scanf("%d%d", &a,&b);
        A[i] = {a,b};
    }
    A[++n] = {10000, 10000};
    for (int i=0; i<=n; i++) {
        for (int j=0; j<=n; j++) {
            if (i==j) continue;
            dist[i].pb({d(A[i], A[j]), j});
        }
        sort(dist[i].begin(), dist[i].end());
    }
    int le = 1, ri = 1500, res;
    while (le <= ri) {
        int mid = (le+ri)/2;
        for (int i=1; i<=n; i++) inq[i] = 0;
        queue <pii> q;
        q.push({0, 0}); inq[0] = 1;
        bool flag = false;
        while (q.size()) {
            pii cur = q.front(); q.pop();
            if (cur.fi == n) {
                flag = true;
                break;
            }
            if (cur.se > k) continue;
            for (pdi next : dist[cur.fi]) {
                if (next.fi > mid*10) break;
                if (!inq[next.se]) {
                    q.push({next.se, cur.se+1});
                    inq[next.se] = 1;
                }
            }
        }
        if (flag) {
            ri = mid-1;
            res = mid;
        }
        else le = mid+1;
    }
    printf("%d\n", res);
    return 0;
}