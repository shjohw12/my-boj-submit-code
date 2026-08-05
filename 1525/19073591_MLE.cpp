#include <bits/stdc++.h>
using namespace std;
#define SWAP(x, y) { \
    int ttmp = x; \
    x = y; \
    y = ttmp; \
}

struct puz {
    char a1, a2, a3, a4, a5, a6, a7, a8, a9;
    int lev;
};

bool A[9][9][9][9][9][9][9][9][9];
queue <puz> q;
int main() {
    puz init;
    scanf("%d %d %d %d %d %d %d %d %d", &(init.a1), &(init.a2), &(init.a3), &(init.a4),
    &(init.a5), &(init.a6), &(init.a7), &(init.a8), &(init.a9));
    init.lev = 0;
    q.push(init);
    while (!q.empty()) {
        puz cur = q.front();
        q.pop();
        char a1 = cur.a1;
        char a2 = cur.a2;
        char a3 = cur.a3;
        char a4 = cur.a4;
        char a5 = cur.a5;
        char a6 = cur.a6;
        char a7 = cur.a7;
        char a8 = cur.a8;
        char a9 = cur.a9;
        if ((a1 == 1) && (a2 == 2) && (a3 == 3) && (a4 == 4)
        && (a5 == 5) && (a6 == 6) && (a7 == 7) && (a8 == 8)) {
            printf("%d", cur.lev);
            exit(0);
        }
        if (A[a1][a2][a3][a4][a5][a6][a7][a8][a9]) continue;
        A[a1][a2][a3][a4][a5][a6][a7][a8][a9] = true;
        cur.lev++;
        if (a1 == 0) {
            SWAP(cur.a1, cur.a2);
            q.push(cur);
            SWAP(cur.a1, cur.a2);
            SWAP(cur.a1, cur.a4);
            q.push(cur);
        }
        else if (a2 == 0) {
            SWAP(cur.a2, cur.a1);
            q.push(cur);
            SWAP(cur.a2, cur.a1);
            SWAP(cur.a2, cur.a3);
            q.push(cur);
            SWAP(cur.a2, cur.a3);
            SWAP(cur.a2, cur.a5);
            q.push(cur);
        }
        else if (a3 == 0) {
            SWAP(cur.a3, cur.a2);
            q.push(cur);
            SWAP(cur.a3, cur.a2);
            SWAP(cur.a3, cur.a6);
            q.push(cur);
        }
        else if (a4 == 0) {
            SWAP(cur.a4, cur.a1);
            q.push(cur);
            SWAP(cur.a4, cur.a1);
            SWAP(cur.a4, cur.a5);
            q.push(cur);
            SWAP(cur.a4, cur.a5);
            SWAP(cur.a4, cur.a7);
            q.push(cur);
        }
        else if (a5 == 0) {
            SWAP(cur.a5, cur.a2);
            q.push(cur);
            SWAP(cur.a5, cur.a2);
            SWAP(cur.a5, cur.a4);
            q.push(cur);
            SWAP(cur.a5, cur.a4);
            SWAP(cur.a5, cur.a6);
            q.push(cur);
            SWAP(cur.a5, cur.a6);
            SWAP(cur.a5, cur.a8);
            q.push(cur);
        }
        else if (a6 == 0) {
            SWAP(cur.a6, cur.a3);
            q.push(cur);
            SWAP(cur.a6, cur.a3);
            SWAP(cur.a6, cur.a5);
            q.push(cur);
            SWAP(cur.a6, cur.a5);
            SWAP(cur.a6, cur.a9);
            q.push(cur);
        }
        else if (a7 == 0) {
            SWAP(cur.a7, cur.a4);
            q.push(cur);
            SWAP(cur.a7, cur.a4);
            SWAP(cur.a7, cur.a8);
            q.push(cur);
        }
        else if (a8 == 0) {
            SWAP(cur.a8, cur.a5);
            q.push(cur);
            SWAP(cur.a8, cur.a5);
            SWAP(cur.a8, cur.a7);
            q.push(cur);
            SWAP(cur.a8, cur.a7);
            SWAP(cur.a8, cur.a9);
            q.push(cur);
        }
        else {
            SWAP(cur.a9, cur.a6);
            q.push(cur);
            SWAP(cur.a9, cur.a6);
            SWAP(cur.a9, cur.a8);
            q.push(cur);
        }
    }
    printf("-1");
    return 0;
}