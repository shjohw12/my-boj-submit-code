#include <stdio.h>
using namespace std;

int A[50][50];
int n, m, r, c, dir;
int clean = 0;

bool check(int turn)
{
    if (turn == 4) {
        switch (dir) {
            case 0:
                if (A[r+1][c] == 1) return false;
                else {
                    r++;
                    return check(0);
                }
                break;
            case 1:
                if (A[r][c-1] == 1) return false;
                else {
                    c--;
                    return check(0);
                }
                break;
            case 2:
                if (A[r-1][c] == 1) return false;
                else {
                    r--;
                    return check(0);
                }
                break;
            case 3:
                if (A[r][c+1] == 1) return false;
                else {
                    c++;
                    return check(0);
                }
                break;
        }
    }
    bool iscleaned;
    switch (dir) {
        case 0:
            iscleaned = A[r][c - 1];
            break;
        case 1:
            iscleaned = A[r - 1][c];
            break;
        case 2:
            iscleaned = A[r][c + 1];
            break;
        case 3:
            iscleaned = A[r + 1][c];
            break;
    }
    dir = (dir + 3) % 4;
    if (iscleaned) return check(turn + 1);
    return true;
}

int main()
{
    scanf("%d %d %d %d %d", &n, &m, &r, &c, &dir);
    for (int i = 0; i < n; i++) {
        int *p = A[i];
        for (int j = 0; j < m; j++) {
            scanf(" %d", p + j);
        }
    }

    while (1) {
        A[r][c] = 2;
        clean++;
        if (check(0)) {
            switch (dir) {
                case 0:
                    r--;
                    break;
                case 1:
                    c++;
                    break;
                case 2:
                    r++;
                    break;
                case 3:
                    c--;
                    break;
            }
        }
        else break;
    }
    printf("%d", clean);
    return 0;
}