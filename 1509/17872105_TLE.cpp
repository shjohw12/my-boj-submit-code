#include <stdio.h>
#include <vector>
using namespace std;
#define size 2501

bool is_pal[size][size];
char string[size+1];
vector < pair <int, int> > v;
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
    char c;
    char p = 0;
    int seq = 0;
    int i;
    for (i = 1; (c = getchar()) != EOF; i++) {
        string[i] = c;
        if (c == p) {
            seq++;
            v.push_back(make_pair(i-seq, i));
            is_pal[i-seq][seq+1] = true;
        }
        else {
            seq = 0;
            v.push_back(make_pair(i, i));
            is_pal[i][1] = true;
            p = c;
        }
    }
    len = i-1;
    string[0] = 0;
    string[i] = -1;
    vector < pair <int, int> > :: iterator iter;
    for (iter = v.begin(); iter != v.end(); iter++) {
        pair <int, int> pr = *iter;
        for (int j = 1;; j++) {
            if (string[pr.first-j] != string[pr.second+j]) break;
            is_pal[pr.first-j][pr.second-pr.first+2*j+1] = true;
        }
    }
    dfs(1, -1);
    printf("%d", res);
    return 0;
}