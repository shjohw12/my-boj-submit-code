#include <stdio.h>
#include <vector>
using namespace std;
#define pb push_back
#define pii pair <int, int>
#define mp make_pair

struct tdata {
    int lev, par, parDist;
};

vector <pii> G[40001];
tdata A[40001];
bool labeled[40001];

void f(int lev, int cur)
{
    vector <pii>::iterator iter;
    vector <pii> v = G[cur];
    for (iter = v.begin(); iter != v.end(); iter++) {
        pii p = *iter;
        if (labeled[p.first]) continue;
        labeled[p.first] = true;
        tdata t;
        t.lev = lev + 1;
        t.par = cur;
        t.parDist = p.second;
        A[p.first] = t;
        f(lev + 1, p.first);
    }
}

int main()
{
    int n;
    scanf("%d", &n);
    while (--n) {
        int a, b, d;
        scanf(" %d %d %d", &a, &b, &d);
        G[a].pb(mp(b, d));
        G[b].pb(mp(a, d));
    }
    labeled[1] = true;
    f(1, 1);
    int m;
    scanf(" %d", &m);
    while (m--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        if (A[a].lev > A[b].lev) {
            int t = a;
            a = b;
            b = t;
        }
        int dist = 0;
        int dif = A[b].lev - A[a].lev;
        while (dif--) {
            dist += A[b].parDist;
            b = A[b].par;
        }
        while (a != b) {
            dist += A[a].parDist + A[b].parDist;
            a = A[a].par;
            b = A[b].par;
        }
        printf("%d\n", dist);
    }
    return 0;
}