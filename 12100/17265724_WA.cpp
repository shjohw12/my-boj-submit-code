#include <stdio.h>
#include <memory.h>
#include <malloc.h>
using namespace std;

typedef int myint[22][22];

struct _array {
    myint A;
};

myint A;
int n;
int max;

void DFS(_array arr, int move)
{
    myint T;
    memcpy(T, arr.A, sizeof(myint));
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
    _array newarr;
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
    memcpy(newarr.A, T, sizeof(myint));
    DFS(newarr, move + 1);
    // down
    memcpy(T, arr.A, sizeof(myint));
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
    memcpy(newarr.A, T, sizeof(myint));
    DFS(newarr, move + 1);
    // left
    memcpy(T, arr.A, sizeof(myint));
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
    memcpy(newarr.A, T, sizeof(myint));
    DFS(newarr, move + 1);
    // right
    memcpy(T, arr.A, sizeof(myint));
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
    memcpy(newarr.A, T, sizeof(myint));
    DFS(newarr, move + 1);
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int *p = A[i];
        for (int j = 1; j <= n; j++) {
            scanf(" %d", p + j);
        }
    }
    _array initarr;
    memcpy(initarr.A, A, sizeof(myint));
    DFS(initarr, 0);
    printf("%d", max);
    return 0;
}