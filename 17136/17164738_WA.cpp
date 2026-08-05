using namespace std;
#include <stdio.h>

bool A[10][10];
int min = 100;

void f(int idx, int _1, int _2, int _3, int _4, int _5, int num)
{
    if (idx == 100) {
        if (num < min) min = num;
        return;
    }
    int r = idx / 10;
    int c = idx % 10;

    if (!A[r][c]) {
        f(idx + 1, _1, _2, _3, _4, _5, num);
    }

    else {
        if (_1 > 0) f(idx + 1, _1 - 1, _2, _3, _4, _5, num + 1);
        if (_2 > 0) {
            if ((r < 9) && (c < 9) && (A[r][c+1]) && (A[r+1][c]) && (A[r+1][c+1])) {
                A[r][c+1] = false;
                A[r+1][c] = false;
                A[r+1][c+1] = false;
                f(idx + 1, _1, _2 - 1, _3, _4, _5, num + 1);
                A[r][c+1] = true;
                A[r+1][c] = true;
                A[r+1][c+1] = true;
            }
            else return;
        }
        if (_3 > 0) {
            if ((r < 8) && (c < 8) && (A[r][c+2]) && (A[r+1][c+2]) &&
            (A[r+2][c]) && (A[r+2][c+1]) && (A[r+2][c+2])) {
                A[r][c+1] = false;
                A[r][c+2] = false;
                A[r+1][c] = false;
                A[r+1][c+1] = false;
                A[r+1][c+2] = false;
                A[r+2][c] = false;
                A[r+2][c+1] = false;
                A[r+2][c+2] = false;
                f(idx + 1, _1, _2, _3 - 1, _4, _5, num + 1);
                A[r][c+1] = true;
                A[r][c+2] = true;
                A[r+1][c] = true;
                A[r+1][c+1] = true;
                A[r+1][c+2] = true;
                A[r+2][c] = true;
                A[r+2][c+1] = true;
                A[r+2][c+2] = true;
            }
            else return;
        }
        if (_4 > 0) {
            if ((r < 7) && (c < 7) && (A[r][c+3]) && (A[r+1][c+3]) && (A[r+2][c+3])
            && (A[r+3][c]) && (A[r+3][c+1]) && (A[r+3][c+2]) && (A[r+3][c+3])) {
                 A[r][c+1] = false;
                A[r][c+2] = false;
                A[r][c+3] = false;
                A[r+1][c] = false;
                A[r+1][c+1] = false;
                A[r+1][c+2] = false;
                A[r+1][c+3] = false;
                A[r+2][c] = false;
                A[r+2][c+1] = false;
                A[r+2][c+2] = false;
                A[r+2][c+3] = false;
                A[r+3][c] = false;
                A[r+3][c+1] = false;
                A[r+3][c+2] = false;
                A[r+3][c+3] = false;
                f(idx + 1, _1, _2, _3, _4 - 1, _5, num + 1);
                A[r][c+1] = true;
                A[r][c+2] = true;
                A[r][c+3] = true;
                A[r+1][c] = true;
                A[r+1][c+1] = true;
                A[r+1][c+2] = true;
                A[r+1][c+3] = true;
                A[r+2][c] = true;
                A[r+2][c+1] = true;
                A[r+2][c+2] = true;
                A[r+2][c+3] = true;
                A[r+3][c] = true;
                A[r+3][c+1] = true;
                A[r+3][c+2] = true;
                A[r+3][c+3] = true;
            }
            else return;
        }
        if (_5 > 0) {
            if ((r < 6) && (c < 6) && (A[r][c+4]) && (A[r+1][c+4]) && (A[r+2][c+4])
            && (A[r+3][c+4]) && (A[r+4][c]) && (A[r+4][c+1]) && (A[r+4][c+2]) &&
            (A[r+4][c+3]) && (A[r+4][c+4])) {
                A[r][c+1] = false;
                A[r][c+2] = false;
                A[r][c+3] = false;
                A[r][c+4] = false;
                A[r+1][c] = false;
                A[r+1][c+1] = false;
                A[r+1][c+2] = false;
                A[r+1][c+3] = false;
                A[r+1][c+4] = false;
                A[r+2][c] = false;
                A[r+2][c+1] = false;
                A[r+2][c+2] = false;
                A[r+2][c+3] = false;
                A[r+2][c+4] = false;
                A[r+3][c] = false;
                A[r+3][c+1] = false;
                A[r+3][c+2] = false;
                A[r+3][c+3] = false;
                A[r+3][c+4] = false;
                A[r+4][c] = false;
                A[r+4][c+1] = false;
                A[r+4][c+2] = false;
                A[r+4][c+3] = false;
                A[r+4][c+4] = false;
                f(idx + 1, _1, _2, _3, _4, _5 - 1, num + 1);
                A[r][c+1] = true;
                A[r][c+2] = true;
                A[r][c+3] = true;
                A[r][c+4] = true;
                A[r+1][c] = true;
                A[r+1][c+1] = true;
                A[r+1][c+2] = true;
                A[r+1][c+3] = true;
                A[r+1][c+4] = true;
                A[r+2][c] = true;
                A[r+2][c+1] = true;
                A[r+2][c+2] = true;
                A[r+2][c+3] = true;
                A[r+2][c+4] = true;
                A[r+3][c] = true;
                A[r+3][c+1] = true;
                A[r+3][c+2] = true;
                A[r+3][c+3] = true;
                A[r+3][c+4] = true;
                A[r+4][c] = true;
                A[r+4][c+1] = true;
                A[r+4][c+2] = true;
                A[r+4][c+3] = true;
                A[r+4][c+4] = true;
            }
            else return;
        }
    }

}

int main()
{
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            int t;
            scanf("%d", &t);
            getchar();
            if (t) A[i][j] = true;
        }
    }

    f(0, 5, 5, 5, 5, 5, 0);
    if (min == 100) printf("%d", -1);
    else printf("%d", min);
    return 0;
}