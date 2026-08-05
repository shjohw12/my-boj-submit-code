#include <bits/stdc++.h>
using namespace std;
#define mp make_pair
#define Swap(x, y) { \
    int Tmp = x; \
    x = y; \
    y = Tmp; \
}
#define pznum (a1 + a2*10 + a3*100 + a4*1000 + a5*10000 + a6*100000 + a7*1000000 + a8*10000000 + a9*100000000)
typedef pair <int, int> pii;
const int Size = 4e5;

map <int, int> m;
bool A[Size];
queue <pii> q;

int main() {
    int P[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    int iter = 0;
    int a1, a2, a3, a4, a5, a6, a7, a8, a9;
    do {
        a1 = P[0], a2 = P[1], a3 = P[2], a4 = P[3], a5 = P[4], a6 = P[5],
        a7 = P[6], a8 = P[7], a9 = P[8];
        m[pznum] = iter++;
    } while (next_permutation(P, P + 9));
    scanf("%d %d %d %d %d %d %d %d %d", &a1, &a2, &a3, &a4, &a5, &a6, &a7, &a8, &a9);
    q.push(mp(pznum, 0));
    while (!q.empty()) {
        pii p = q.front();
        q.pop();
        int a = p.first;
        a -= (a9 = a / 100000000) * 100000000;
        a -= (a8 = a / 10000000) * 10000000;
        a -= (a7 = a / 1000000) * 1000000;
        a -= (a6 = a / 100000) * 100000;
        a -= (a5 = a / 10000) * 10000;
        a -= (a4 = a / 1000) * 1000;
        a -= (a3 = a / 100) * 100;
        a -= (a2 = a / 10) * 10;
        a1 = a;
        if ((a1 == 1) && (a2 == 2) && (a3 == 3) && (a4 == 4)
        && (a5 == 5) && (a6 == 6) && (a7 == 7) && (a8 == 8)) {
            printf("%d", p.second);
            exit(0);
        }
        int idx = m[pznum];
        if (A[idx]) continue;
        A[idx] = true;
        p.second++;
        if (a1 == 0) {
            Swap(a1, a2);
            q.push(mp(pznum, p.second));
            Swap(a1, a2);
            Swap(a1, a4);
            q.push(mp(pznum, p.second));
        }
        else if (a2 == 0) {
            Swap(a2, a1);
            q.push(mp(pznum, p.second));
            Swap(a2, a1);
            Swap(a2, a3);
            q.push(mp(pznum, p.second));
            Swap(a2, a3);
            Swap(a2, a5);
            q.push(mp(pznum, p.second));
        }
        else if (a3 == 0) {
            Swap(a3, a2);
            q.push(mp(pznum, p.second));
            Swap(a3, a2);
            Swap(a3, a6);
            q.push(mp(pznum, p.second));
        }
        else if (a4 == 0) {
            Swap(a4, a1);
            q.push(mp(pznum, p.second));
            Swap(a4, a1);
            Swap(a4, a5);
            q.push(mp(pznum, p.second));
            Swap(a4, a5);
            Swap(a4, a7);
            q.push(mp(pznum, p.second));
        }
        else if (a5 == 0) {
            Swap(a5, a2);
            q.push(mp(pznum, p.second));
            Swap(a5, a2);
            Swap(a5, a4);
            q.push(mp(pznum, p.second));
            Swap(a5, a4);
            Swap(a5, a6);
            q.push(mp(pznum, p.second));
            Swap(a5, a6);
            Swap(a5, a8);
            q.push(mp(pznum, p.second));
        }
        else if (a6 == 0) {
            Swap(a6, a3);
            q.push(mp(pznum, p.second));
            Swap(a6, a3);
            Swap(a6, a5);
            q.push(mp(pznum, p.second));
            Swap(a6, a5);
            Swap(a6, a9);
            q.push(mp(pznum, p.second));
        }
        else if (a7 == 0) {
            Swap(a7, a4);
            q.push(mp(pznum, p.second));
            Swap(a7, a4);
            Swap(a7, a8);
            q.push(mp(pznum, p.second));
        }
        else if (a8 == 0) {
            Swap(a8, a5);
            q.push(mp(pznum, p.second));
            Swap(a8, a5);
            Swap(a8, a7);
            q.push(mp(pznum, p.second));
            Swap(a8, a7);
            Swap(a8, a9);
            q.push(mp(pznum, p.second));
        }
        else {
            Swap(a9, a6);
            q.push(mp(pznum, p.second));
            Swap(a9, a6);
            Swap(a9, a8);
            q.push(mp(pznum, p.second));
        }
    }
    printf("-1");
    return 0;
}