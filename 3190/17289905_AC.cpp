#include <stdio.h>
#include <memory.h>
using namespace std;

struct turn {
    int sec;
    bool isleft;
};

struct point {
    int row;
    int col;
};

int A[101][101]; // 0 wall 1 valid 2 apple 3 up 4 down 5 left 6 right
turn T[102];
int n;

int main()
{
    scanf("%d", &n);
    int k;
    scanf(" %d", &k);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            A[i][j] = 1;
        }
    }
    while (k--) {
        int i, j;
        scanf(" %d %d", &i, &j);
        A[i][j] = 2;
    }
    scanf(" %d", &k);
    int idx = 1;
    while (k--) {
        int s;
        char c;
        scanf(" %d %c", &s, &c);
        T[idx].sec = s;
        T[idx++].isleft = ((c == 'L') ? true : false);
    }
    int sec = 0;
    idx = 1;
    point head;
    head.row = 1;
    head.col = 1;
    point tail;
    tail.row = 1;
    tail.col = 1;
    A[1][1] = 6;
    while (1) {
        int head_sts = A[head.row][head.col];
        int org_dir = head_sts;
        switch (head_sts) {
            case 3:
                head.row--;
                break;
            case 4:
                head.row++;
                break;
            case 5:
                head.col--;
                break;
            case 6:
                head.col++;
                break;
        }
        head_sts = A[head.row][head.col];
        if ((!head_sts) || (head_sts > 2)) break; // wall
        if (head_sts == 1) {
            int tail_sts = A[tail.row][tail.col];
            A[tail.row][tail.col] = 1;
            switch (tail_sts) {
                case 3:
                    tail.row--;
                    break;
                case 4:
                    tail.row++;
                    break;
                case 5:
                    tail.col--;
                    break;
                case 6:
                    tail.col++;
                    break;
            }
        }
        head_sts = A[head.row][head.col];
        if (T[idx].sec == sec + 1) {
            bool left = T[idx++].isleft;
            switch (org_dir) {
                case 3:
                    if (left) org_dir = 5;
                    else org_dir = 6;
                    break;
                case 4:
                    if (left) org_dir = 6;
                    else org_dir = 5;
                    break;
                case 5:
                    if (left) org_dir = 4;
                    else org_dir = 3;
                    break;
                case 6:
                    if (left) org_dir = 3;
                    else org_dir = 4;
                    break;
            }
        }
        A[head.row][head.col] = org_dir;
        sec++;
    }

    printf("%d", sec + 1);
    return 0;
}