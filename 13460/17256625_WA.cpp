#include <stdio.h>
#include <queue>
using namespace std;

struct loc {
    int rr;
    int rc;
    int br;
    int bc;
    int mv;
};
queue <loc> q;
int holerow;
int holecol;
bool A[11][11];
int n, m;
int main()
{
    scanf("%d %d", &n, &m);
    int rr, rc, br, bc;
    for (int i = 1; i <= n; i++) {
        getchar();
        for (int j = 1; j <= m; j++) {
            char c = getchar();
            switch (c) {
                case '.':
                    A[i][j] = true;
                    break;
                case 'R':
                    rr = i;
                    rc = j;
                    A[i][j] = true;
                    break;
                case 'B':
                    br = i;
                    bc = j;
                    A[i][j] = true;
                    break;
                case 'O':
                    holerow = i;
                    holecol = j;
                    break;
            }
        }
    }

    loc tloc;
    tloc.rr = rr;
    tloc.rc = rc;
    tloc.br = br;
    tloc.bc = bc;
    tloc.mv = 0;
    q.push(tloc);
    while (!q.empty()) {
        tloc = q.front();
        q.pop();
        int redrow, redcol, bluerow, bluecol, move = tloc.mv + 1;
        if (move > 10) break;
        bool isredbigger, bluehole;
        loc nloc;

        isredbigger = (redrow > bluerow) ? true : false;
        // up
        redrow = tloc.rr;
        redcol = tloc.rc;
        bluerow = tloc.br;
        bluecol = tloc.bc;
        bluehole = false;
        while (bluerow > 2) {
            if (A[bluerow - 1][bluecol]) {
                bluerow--;
            }
            else {
                if ((bluerow - 1 == holerow) &&
                (bluecol == holecol)) bluehole = true;
                break;
            }
        }
        if (!bluehole) {
            while (redrow > 2) {
                if (A[redrow - 1][redcol]) {
                    redrow--;
                }
                else {
                    if ((redrow - 1 == holerow) &&
                    (redcol == holecol)) {
                        printf("%d", move);
                        return 0;
                    }
                    break;
                }
            }
            if ((redrow == bluerow) &&
            (redcol == bluecol)) { // crash
                if (isredbigger) redrow++;
                else bluerow++;
            }
            if (!((redrow == tloc.rr) && (redcol == tloc.rc) &&
            (bluerow == tloc.br) && (bluecol == tloc.bc))) {
                nloc.rr = redrow;
                nloc.rc = redcol;
                nloc.br = bluerow;
                nloc.bc = bluecol;
                nloc.mv = move;
                q.push(nloc);
            }
        }

        // down
        redrow = tloc.rr;
        redcol = tloc.rc;
        bluerow = tloc.br;
        bluecol = tloc.bc;
        bluehole = false;
        while (bluerow < n - 1) {
            if (A[bluerow + 1][bluecol]) {
                bluerow++;
            }
            else {
                if ((bluerow + 1 == holerow) &&
                (bluecol == holecol)) bluehole = true;
                break;
            }
        }
        if (!bluehole) {
            while (redrow < n - 1) {
                if (A[redrow + 1][redcol]) {
                    redrow++;
                }
                else {
                    if ((redrow + 1 == holerow) &&
                    (redcol == holecol)) {
                        printf("%d", move);
                        return 0;
                    }
                    break;
                }
            }
            if ((redrow == bluerow) &&
            (redcol == bluecol)) { // crash
                if (isredbigger) bluerow--;
                else redrow--;
            }
            if (!((redrow == tloc.rr) && (redcol == tloc.rc) &&
            (bluerow == tloc.br) && (bluecol == tloc.bc))) {
                nloc.rr = redrow;
                nloc.rc = redcol;
                nloc.br = bluerow;
                nloc.bc = bluecol;
                nloc.mv = move;
                q.push(nloc);
            }
        }

        isredbigger = (redcol > bluecol) ? true : false;
        // left
        redrow = tloc.rr;
        redcol = tloc.rc;
        bluerow = tloc.br;
        bluecol = tloc.bc;
        bluehole = false;
        while (bluecol > 2) {
            if (A[bluerow][bluecol - 1]) {
                bluecol--;
            }
            else {
                if ((bluerow == holerow) &&
                (bluecol - 1 == holecol)) bluehole = true;
                break;
            }
        }
        if (!bluehole) {
            while (redcol > 2) {
                if (A[redrow][redcol - 1]) {
                    redcol--;
                }
                else {
                    if ((redrow == holerow) &&
                    (redcol - 1 == holecol)) {
                        printf("%d", move);
                        return 0;
                    }
                    break;
                }
            }
            if ((redrow == bluerow) &&
            (redcol == bluecol)) { // crash
                if (isredbigger) redcol++;
                else bluecol++;
            }
            if (!((redrow == tloc.rr) && (redcol == tloc.rc) &&
            (bluerow == tloc.br) && (bluecol == tloc.bc))) {
                nloc.rr = redrow;
                nloc.rc = redcol;
                nloc.br = bluerow;
                nloc.bc = bluecol;
                nloc.mv = move;
                q.push(nloc);
            }
        }

        //right
        redrow = tloc.rr;
        redcol = tloc.rc;
        bluerow = tloc.br;
        bluecol = tloc.bc;
        bluehole = false;
        while (bluecol < n - 1) {
            if (A[bluerow][bluecol + 1]) {
                bluecol++;
            }
            else {
                if ((bluerow == holerow) &&
                (bluecol + 1 == holecol)) bluehole = true;
                break;
            }
        }
        if (!bluehole) {
            while (redcol < m - 1) {
                if (A[redrow][redcol + 1]) {
                    redcol++;
                }
                else {
                    if ((redrow == holerow) &&
                    (redcol + 1 == holecol)) {
                        printf("%d", move);
                        return 0;
                    }
                    break;
                }
            }
            if ((redrow == bluerow) &&
            (redcol == bluecol)) { // crash
                if (isredbigger) bluecol--;
                else redcol--;
            }
            if (!((redrow == tloc.rr) && (redcol == tloc.rc) &&
            (bluerow == tloc.br) && (bluecol == tloc.bc))) {
                nloc.rr = redrow;
                nloc.rc = redcol;
                nloc.br = bluerow;
                nloc.bc = bluecol;
                nloc.mv = move;
                q.push(nloc);
            }
        }
    }

    printf("-1");
    return 0;
}