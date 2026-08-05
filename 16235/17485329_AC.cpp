#include <stdio.h>
#include <deque>
using namespace std;

int A[11][11]; // added mineral
int C[11][11]; // curruent mineral
deque <int> T[101]; // tree
int n, m, kk;
int res = 0;
int main()
{
    scanf("%d %d %d", &n, &m, &kk);
    int res = m;
    for (int i = 1; i <= n; i++) {
        int *p = A[i];
        for (int j = 1; j <= n; j++) {
            scanf(" %d", p + j);
            C[i][j] = 5;
        }
    }
    while (m--) {
        int x, y, z;
        scanf(" %d %d %d", &x, &y, &z);
        T[(x - 1) * n + y].push_back(z);
    }
    while (kk--) {
        // spring & summer
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                int idx = (i - 1) * n + j;
                deque <int> l = T[idx];
                int tnum = l.size();
                for (int k = 0; k < tnum; k++) {
                    int t = l[k];
                    if (t <= C[i][j]) {
                        C[i][j] -= t;
                        T[idx][k] = t + 1;
                    }
                    else {
                        int it = tnum - k;
                        res -= it;
                        while (it--) {
                            C[i][j] += (T[idx].back() / 2);
                            T[idx].pop_back();
                        }
                        break;
                    }
                }
            }
        }
        // fall & winter
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                int idx = (i - 1) * n + j;
                deque <int> l = T[idx];
                int tnum = l.size();
                for (int k = 0; k < tnum; k++) {
                    int t = l[k];
                    if (t % 5 == 0) {
                        int nidx, ridx;
                        if (i > 1) {
                            ridx = (i - 2) * n;
                            if (j > 1) {
                                nidx = ridx + j - 1;
                                T[nidx].push_front(1);
                                res++;
                            }
                            nidx = ridx + j;
                            T[nidx].push_front(1);
                            res++;
                            if (j < n) {
                                nidx = ridx + j + 1;
                                T[nidx].push_front(1);
                                res++;
                            }
                        }
                        ridx = (i - 1) * n;
                        if (j > 1) {
                            nidx = ridx + j - 1;
                            T[nidx].push_front(1);
                            res++;
                        }
                        if (j < n) {
                            nidx = ridx + j + 1;
                            T[nidx].push_front(1);
                            res++;
                        }
                        if (i < n) {
                            ridx = i * n;
                            if (j > 1) {
                                nidx = ridx + j - 1;
                                T[nidx].push_front(1);
                                res++;
                            }
                            nidx = ridx + j;
                            T[nidx].push_front(1);
                            res++;
                            if (j < n) {
                                nidx = ridx + j + 1;
                                T[nidx].push_front(1);
                                res++;
                            }
                        }
                    }
                }
                C[i][j] += A[i][j];
            }
        }
    }
    printf("%d", res);
    return 0;
}