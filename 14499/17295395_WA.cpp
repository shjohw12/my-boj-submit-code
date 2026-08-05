#include <stdio.h>
using namespace std;

int A[20][20];
int main()
{
    int n, m, x, y, k;
    scanf("%d %d %d %d %d", &n, &m, &x, &y, &k);
    for (int i = 0; i < n; i++) {
        int *p = A[i];
        for (int j = 0; j < m; j++) {
            scanf(" %d", p + j);
        }
    }
    int above = 0, below = 0, front = 0, behind = 0, left = 0, right = 0;
    while (k--) {
        int move;
        scanf(" %d", &move);
        bool invalid = false;
        int t = above;
        switch (move) {
            case 1:
                if (y == n-1) {
                    invalid = true;
                    break;
                }
                above = left;
                left = below;
                below = right;
                right = t;
                y++;
                break;
            case 2:
                if (y == 0) {
                    invalid = true;
                    break;
                }
                above = right;
                right = below;
                below = left;
                left = t;
                y--;
                break;
            case 3:
                if (x == 0) {
                    invalid = true;
                    break;
                }
                above = front;
                front = below;
                below = behind;
                behind = t;
                x--;
                break;
            case 4:
                if (x == n-1) {
                    invalid = true;
                    break;
                }
                above = behind;
                behind = below;
                below = front;
                front = t;
                x++;
                break;
        }
        if (invalid) continue;
        if (A[x][y]) {
            below = A[x][y];
            A[x][y] = 0;
        }
        else A[x][y] = below;
        printf("%d\n", above);
    }
    return 0;
}