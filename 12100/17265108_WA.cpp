#include <stdio.h>
#include <memory.h>
#include <malloc.h>
using namespace std;

struct _array {
    int **A;
};

int **A;
int n;
int max;

void DFS(_array arr, int move)
{
    int **T = arr.A;
    if (move == 5) {
        int tmax = 0;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (T[i][j] > tmax) tmax = T[i][j];
            }
        }
        if (tmax > max) max = tmax;
        return;
    }

    // up
    for (int i = 1; i <= n; i++) { // col
        int wall = 0;
        for (int j = 1; j <= n; j++) { // row
            int cur = T[j][i];
            if (cur) {
                T[j][i] = 0;
                if (cur == T[wall][i]) {
                    T[wall][i] = cur * 2;
                }
                else {
                    T[++wall][i] = cur;
                }
            }
        }
    }
    _array newarr;
    newarr.A = T;
    DFS(newarr, move + 1);
    // down
    T = arr.A;
    for (int i = 1; i <= n; i++) { // col
        int wall = n + 1;
        for (int j = n; j >= 1; j--) { // row
            int cur = T[j][i];
            if (cur) {
                T[j][i] = 0;
                if (cur == T[wall][i]) {
                    T[wall][i] = cur * 2;
                }
                else {
                    T[--wall][i] = cur;
                }
            }
        }
    }
    newarr.A = T;
    DFS(newarr, move + 1);
    // left
    T = arr.A;
    for (int i = 1; i <= n; i++) { // row
        int wall = 0;
        for (int j = 1; j <= n; j++) { // col
            int cur = T[i][j];
            if (cur) {
                T[i][j] = 0;
                if (cur == T[i][wall]) {
                    T[i][wall] = cur * 2;
                }
                else {
                    T[i][++wall] = cur;
                }
            }
        }
    }
    newarr.A = T;
    DFS(newarr, move + 1);
    // right
    T = arr.A;
    for (int i = 1; i <= n; i++) { // row
        int wall = n + 1;
        for (int j = n; j >= 1; j--) { // col
            int cur = T[i][j];
            if (cur) {
                T[i][j] = 0;
                if (cur == T[i][wall]) {
                    T[i][wall] = cur * 2;
                }
                else {
                    T[i][--wall] = cur;
                }
            }
        }
    }
    newarr.A = T;
    DFS(newarr, move + 1);
}

int main()
{
    scanf("%d", &n);
    A = (int**)malloc(sizeof(int*) * (n+2));
    for (int i = 0; i < (n+2); i++) {
        A[i] = (int*)malloc(sizeof(int) * (n+2));
    }
    for (int i = 1; i <= n; i++) {
        int *p = A[i];
        for (int j = 1; j <= n; j++) {
            scanf(" %d", p + j);
        }
    }
    _array initarr;
    initarr.A = A;
    DFS(initarr, 0);
    printf("%d", max);
    return 0;
}