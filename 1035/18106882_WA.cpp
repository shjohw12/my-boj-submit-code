#include <stdio.h>
#include <memory.h>
#include <utility>
using namespace std;

int B[7][7];
int T[7][7];
pair <int, int> P[5];
int pnum = 0;

int connected(int row, int col)
{
    T[row][col] = 1;
    int cnum = 0;
    if (T[row - 1][col] == 2) {
        cnum += connected(row - 1, col);
    }
    if (T[row + 1][col] == 2) {
        cnum += connected(row + 1, col);
    }
    if (T[row][col - 1] == 2) {
        cnum += connected(row, col - 1);
    }
    if (T[row][col + 1] == 2) {
        cnum += connected(row, col + 1);
    }
    return cnum + 1;
}

int move(int num)
{
    // check connected
    memcpy(T, B, sizeof(int)*49);
    if (connected(P[0].first, P[0].second) == pnum) return num;
    int idx, dir, dec = -1, con = -1;
    for (int i = 0; i < pnum; i++) {
        pair <int, int> cp = P[i];
        int upleft = 0, up = 0, upright = 0, left = 0,
        right = 0, downleft = 0, down = 0, downright = 0;
        for (int j = 0; j < pnum; j++) {
            if (i == j) continue;
            pair <int, int> np = P[j];
            if (cp.first < np.first) {
                if (cp.second < np.second) downright++;
                else if (cp.second > np.second) downleft++;
                else down++;
            }
            else if (cp.first > np.first) {
                if (cp.second < np.second) upright++;
                else if (cp.second > np.second) upleft++;
                else up++;
            }
            else {
                if (cp.second < np.second) right++;
                else left++;
            }
        }
        // up
        if (B[cp.first - 1][cp.second] == 1) {
            int tdec = upleft + up + upright - (left + right + downleft + down + downright);
            if (tdec > dec) {
                dec = tdec;
                idx = i;
                dir = 1;
                memcpy(T, B, sizeof(int)*49);
                con = connected(P[idx].first, P[idx].second);
            }
            else if (tdec == dec) {
                memcpy(T, B, sizeof(int)*49);
                int ncon = connected(P[i].first, P[i].second);
                if (ncon < con) {
                    ncon = con;
                    idx = i;
                    dir = 1;
                }
            }
        }
        // down
        if (B[cp.first + 1][cp.second] == 1) {
            int tdec = downleft + down + downright - (left + right + upleft + up + upright);
            if (tdec > dec) {
                dec = tdec;
                idx = i;
                dir = 2;
                memcpy(T, B, sizeof(int)*49);
                con = connected(P[idx].first, P[idx].second);
            }
            else if (tdec == dec) {
                memcpy(T, B, sizeof(int)*49);
                int ncon = connected(P[i].first, P[i].second);
                if (ncon < con) {
                    ncon = con;
                    idx = i;
                    dir = 2;
                }
            }
        }
        // left
        if (B[cp.first][cp.second - 1] == 1) {
            int tdec = upleft + left + downleft - (up + down + upright + right + downright);
            if (tdec > dec) {
                dec = tdec;
                idx = i;
                dir = 3;
                memcpy(T, B, sizeof(int)*49);
                con = connected(P[idx].first, P[idx].second);
            }
            else if (tdec == dec) {
                memcpy(T, B, sizeof(int)*49);
                int ncon = connected(P[i].first, P[i].second);
                if (ncon < con) {
                    ncon = con;
                    idx = i;
                    dir = 3;
                }
            }
        }
        // right
        if (B[cp.first][cp.second + 1] == 1) {
            int tdec = upright + right + downright - (up + down + upleft + left + downleft);
            if (tdec > dec) {
                dec = tdec;
                idx = i;
                dir = 4;
                memcpy(T, B, sizeof(int)*49);
                con = connected(P[idx].first, P[idx].second);
            }
            else if (tdec == dec) {
                memcpy(T, B, sizeof(int)*49);
                int ncon = connected(P[i].first, P[i].second);
                if (ncon < con) {
                    ncon = con;
                    idx = i;
                    dir = 4;
                }
            }
        }
    }
    pair <int, int> p = P[idx];
    B[p.first][p.second] = 1;
    switch (dir) {
        case 1:
            P[idx].first = --p.first;
            break;
        case 2:
            P[idx].first = ++p.first;
            break;
        case 3:
            P[idx].second = --p.second;
            break;
        case 4:
            P[idx].second = ++p.second;
            break;
    }
    B[p.first][p.second] = 2;
    return move(num + 1);
}

int main()
{
    for (int i = 1; i <= 5; i++) {
        for (int j = 1; j <= 5; j++) {
            char c;
            if ((c = getchar()) == '*') {
                P[pnum++] = make_pair(i, j);
                B[i][j] = 2;
            }
            else B[i][j] = 1;
        }
        getchar();
    }
    printf("%d", move(0));
    return 0;
}