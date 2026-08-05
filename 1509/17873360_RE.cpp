#include <stdio.h>
#include <string.h>
using namespace std;
#define SIZE (2501)

bool is_pal[SIZE][SIZE];
char string[SIZE+1];
int len;
unsigned res = -1;

void dfs(int idx, int cut)
{
    if (idx > len) {
        if (cut < res) res = cut;
        return;
    }
    for (int i = 1; i <= len-idx+1; i++) {
        if (is_pal[idx][i]) dfs(idx+i, cut+1);
    }
}

int main()
{
    scanf("%s", string+1);
    len = strlen(string+1);
    string[0] = -1;
    char p = 0;
    int seq;
    for (int i = 1; i <= len; i++) {
        if (string[i] == p) {
            seq++;
            is_pal[i-seq+1][seq] = true;
        }
        else {
            for (int j = 1;; j++) {
                if (string[i-seq-j] != string[i+j-1]) break;
                is_pal[i-seq-j][seq+2*j] = true;
            }
            seq = 1;
            is_pal[i][1] = true;
            p = string[i];
        }
    }

    dfs(1, -1);
    printf("%d", res);
    return 0;
}