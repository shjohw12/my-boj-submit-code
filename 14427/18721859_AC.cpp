#include <bits/stdc++.h>
using namespace std;
#define mp make_pair
typedef pair <int, int> pii;

int A[100001];
priority_queue < pii, vector <pii>, greater <pii> > pq;
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int a;
        scanf(" %d", &a);
        A[i] = a;
        pq.push(mp(a, i));
    }
    int m;
    scanf(" %d", &m);
    while (m--) {
        int qr;
        scanf(" %d", &qr);
        if (qr == 1) {
            int i, v;
            scanf(" %d %d", &i, &v);
            A[i] = v;
            pq.push(mp(v, i));
        }
        else {
            pii p = pq.top();
            while (A[p.second] != p.first) {
                pq.pop();
                p = pq.top();
            }
            printf("%d\n", p.second);
        }
    }
    return 0;
}