#include <stdio.h>
#include <memory.h>
using namespace std;
#define SIZE 2500

bool is_pal[SIZE+1][SIZE+1];
char string[SIZE+1];
int min[SIZE+1];
unsigned mincut;
int len;

void dfs(int idx, int cut)
{
    if (cut == mincut) return;
    if (idx > len) {
        mincut = cut;
        return;
    }
    if (min[idx]) {
        if (cut + min[idx] < mincut)
            mincut = cut + min[idx];
        return;
    }

    for (int i = len-idx+1; i > 1; i--) {
        if (is_pal[idx][i]) dfs(idx+i, cut+1);
    }
    dfs(idx+1, cut+1);
}

int main()
{
    char c;
    int i;
    string[0] = 0;
    for (i = 1; (c = getchar()) != EOF; i++) {
        string[i] = c;
        is_pal[i][1] = true;
        for (int j = 1; j < i-1; j++) {
            if ( (is_pal[j+1][i-j-1]) && (c == string[j]) )
                is_pal[j][i-j+1] = true;
        }
        if (c == string[i-1]) is_pal[i-1][2] = true;
    }
    len = i-1;

    for (i = len; i > 1; i--) {
        mincut = -1;
        dfs(i, 0);
        min[i] = mincut;
    }
    mincut = -1;
    dfs(1, 0);
    printf("%d", mincut);
    return 0;
}