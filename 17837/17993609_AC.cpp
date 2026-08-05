#include <stdio.h>
#include <memory.h>
#include <vector>
using namespace std;

struct st {
    int row;
    int col;
    int height;
    int dir;
};

vector <int> v[13][13];
char A[14][14];
st S[11];
int n, k;
int main()
{
    memset(A, 2, sizeof(char)*14*14);
    scanf("%d %d", &n, &k);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            char inp;
            scanf(" %d", &inp);
            A[i][j] = inp;
        }
    }
    for (int i = 1; i <= k; i++) {
        st t;
        scanf(" %d %d %d", &(t.row), &(t.col), &(t.dir));
        t.height = 1;
        S[i] = t;
        v[t.row][t.col].push_back(i);
    }
    for (int i = 1; i <= 1000; i++) {
        for (int j = 1; j <= k; j++) {
            st t = S[j];
            int newrow = t.row;
            int newcol = t.col;
            int curheight = t.height;
            int curdir = t.dir;
            switch (curdir) {
                case 1:
                   newcol += 1;
                   break;
                case 2:
                    newcol -= 1;
                    break;
                case 3:
                    newrow -= 1;
                    break;
                case 4:
                    newrow += 1;
                    break;
            }
            int newheight = v[newrow][newcol].size();
            int orgsize = v[t.row][t.col].size();
            switch (A[newrow][newcol]) {
                case 0:
                    for (int l = curheight; l <= orgsize; l++) {
                        int curst = v[t.row][t.col][l-1];
                        S[curst].row = newrow;
                        S[curst].col = newcol;
                        S[curst].height = newheight + l - curheight + 1;
                        v[newrow][newcol].push_back(curst);
                    }
                    for (int l = curheight; l <= orgsize; l++) v[t.row][t.col].pop_back();
                    break;
                case 1:
                    for (int l = orgsize; l >= curheight; l--) {
                        int curst = v[t.row][t.col][l-1];
                        S[curst].row = newrow;
                        S[curst].col = newcol;
                        S[curst].height = newheight + orgsize - l + 1;
                        v[newrow][newcol].push_back(curst);
                    }
                    for (int l = orgsize; l >= curheight; l--) v[t.row][t.col].pop_back();
                    break;
                case 2:
                    S[j].dir = (curdir % 2 == 0) ? curdir - 1 : curdir + 1;
                    newrow = t.row;
                    newcol = t.col;
                    curdir = S[j].dir;
                    switch (curdir) {
                        case 1:
                            newcol += 1;
                            break;
                        case 2:
                            newcol -= 1;
                            break;
                        case 3:
                            newrow -= 1;
                            break;
                        case 4:
                            newrow += 1;
                            break;
                    }
                    newheight = v[newrow][newcol].size();
                    switch (A[newrow][newcol]) {
                        case 0:
                            for (int l = curheight; l <= orgsize; l++) {
                                int curst = v[t.row][t.col][l-1];
                                S[curst].row = newrow;
                                S[curst].col = newcol;
                                S[curst].height = newheight + l - curheight + 1;
                                v[newrow][newcol].push_back(curst);
                            }
                            for (int l = curheight; l <= orgsize; l++) v[t.row][t.col].pop_back();
                            break;
                        case 1:
                            for (int l = orgsize; l >= curheight; l--) {
                                int curst = v[t.row][t.col][l-1];
                                S[curst].row = newrow;
                                S[curst].col = newcol;
                                S[curst].height = newheight + orgsize - l + 1;
                                v[newrow][newcol].push_back(curst);
                            }
                            for (int l = orgsize; l >= curheight; l--) v[t.row][t.col].pop_back();
                            break;
                    }
                    break;
            }
            if (v[newrow][newcol].size() >= 4) {
                printf("%d", i);
                return 0;
            }
        }
    }
    printf("-1");
    return 0;
}