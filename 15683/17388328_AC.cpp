#include <stdio.h>
#include <memory.h>
using namespace std;

#define detect_up(); \
{ \
    for (int i = row - 1; i >= 0; i--) { \
        int s = new_array.A[i][col]; \
        if (s == 6) break; \
        if (s == 0) { \
            new_array.A[i][col] = 7; \
            tcnt++; \
        } \
    } \
}

#define detect_down(); \
{ \
    for (int i = row + 1; i < n; i++) { \
        int s = new_array.A[i][col]; \
        if (s == 6) break; \
        if (s == 0) { \
            new_array.A[i][col] = 7; \
            tcnt++; \
        } \
    } \
}

#define detect_left(); \
{ \
    for (int i = col - 1; i >= 0; i--) { \
        int s = new_array.A[row][i]; \
        if (s == 6) break; \
        if (s == 0) { \
            new_array.A[row][i] = 7; \
            tcnt++; \
        } \
    } \
}

#define detect_right(); \
{ \
    for (int i = col + 1; i < m; i++) { \
        int s = new_array.A[row][i]; \
        if (s == 6) break; \
        if (s == 0) { \
            new_array.A[row][i] = 7; \
            tcnt++; \
        } \
    } \
}

struct arruct {
    int A[8][8];
};

int res = 0;
int max = 0;
int n, m;

void DFS(int idx, int cnt, arruct cur_array)
{
    if (idx == n*m) {
        if (cnt > max) max = cnt;
        return;
    }
    int row = idx / m, col = idx % m;
    int status = cur_array.A[row][col];
    arruct new_array;
    memcpy(new_array.A, cur_array.A, sizeof(int)*64);
    int tcnt = cnt;
    switch (status) {
        case 1:
            detect_up();
            DFS(idx + 1, tcnt, new_array);
            memcpy(new_array.A, cur_array.A, sizeof(int)*64);
            tcnt = cnt;
            detect_down();
            DFS(idx + 1, tcnt, new_array);
            memcpy(new_array.A, cur_array.A, sizeof(int)*64);
            tcnt = cnt;
            detect_left();
            DFS(idx + 1, tcnt, new_array);
            memcpy(new_array.A, cur_array.A, sizeof(int)*64);
            tcnt = cnt;
            detect_right();
            DFS(idx + 1, tcnt, new_array);
            return;
        case 2:
            detect_up();
            detect_down();
            DFS(idx + 1, tcnt, new_array);
            memcpy(new_array.A, cur_array.A, sizeof(int)*64);
            tcnt = cnt;
            detect_left();
            detect_right();
            DFS(idx + 1, tcnt, new_array);
            return;
        case 3:
            detect_up();
            detect_left();
            DFS(idx + 1, tcnt, new_array);
            memcpy(new_array.A, cur_array.A, sizeof(int)*64);
            tcnt = cnt;
            detect_up();
            detect_right();
            DFS(idx + 1, tcnt, new_array);
            memcpy(new_array.A, cur_array.A, sizeof(int)*64);
            tcnt = cnt;
            detect_down();
            detect_left();
            DFS(idx + 1, tcnt, new_array);
            memcpy(new_array.A, cur_array.A, sizeof(int)*64);
            tcnt = cnt;
            detect_down();
            detect_right();
            DFS(idx + 1, tcnt, new_array);
            return;
        case 4:
            detect_down();
            detect_left();
            detect_right();
            DFS(idx + 1, tcnt, new_array);
            memcpy(new_array.A, cur_array.A, sizeof(int)*64);
            tcnt = cnt;
            detect_up();
            detect_left();
            detect_right();
            DFS(idx + 1, tcnt, new_array);
            memcpy(new_array.A, cur_array.A, sizeof(int)*64);
            tcnt = cnt;
            detect_up();
            detect_down();
            detect_right();
            DFS(idx + 1, tcnt, new_array);
            memcpy(new_array.A, cur_array.A, sizeof(int)*64);
            tcnt = cnt;
            detect_up();
            detect_down();
            detect_left();
            DFS(idx + 1, tcnt, new_array);
            return;
        case 5:
            detect_up();
            detect_down();
            detect_left();
            detect_right();
            DFS(idx + 1, tcnt, new_array);
            return;
        default:
            DFS(idx + 1, tcnt, cur_array);
            return;
    }
}

int main()
{
    scanf("%d %d", &n, &m);
    arruct myarray;
    for (int i = 0; i < n; i++) {
        int *p = myarray.A[i];
        for (int j = 0; j < m; j++) {
            int t;
            scanf(" %d", &t);
            if (t == 0) res++;
            p[j] = t;
        }
    }
    DFS(0, 0, myarray);
    printf("%d", res - max);
    return 0;
}