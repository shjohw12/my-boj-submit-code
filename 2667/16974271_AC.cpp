#include <stdio.h>
#include <vector>
#include <algorithm>

using namespace std;

int map[25][25];
int N;
vector <int> v;

// dir 0: init 1: right 2: left 3: down 4: up
int DFS(int r, int c, int dir)
{
    if ((!map[r][c]) || (r >= N) || (c >= N) || (r < 0) || (c < 0)) return 0;
    map[r][c] = 0;
    switch (dir) {
        case 0:
            return DFS(r, c + 1, 1) + DFS(r + 1, c, 3) + 1;
            break;
        case 1:
            return DFS(r, c + 1, 1) + DFS(r + 1, c, 3)
            + DFS(r - 1, c, 4) + 1;
            break;
        case 2:
            return DFS(r, c - 1, 2) + DFS(r + 1, c, 3)
            + DFS(r - 1, c, 4) + 1;
            break;
        case 3:
            return DFS(r, c + 1, 1) + DFS(r, c - 1, 2)
            + DFS(r + 1, c, 3) + 1;
            break;
        case 4:
            return DFS(r, c + 1, 1) + DFS(r, c - 1, 2)
            + DFS(r - 1, c, 4) + 1;
            break;
    }
}

int main()
{
    scanf("%d", &N);

    for (int i = 0; i < N; i++) {
        getchar();
        for (int j = 0; j < N; j++) {
            char c = getchar();
            map[i][j] = c - '0';
        }
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int res = DFS(i, j, 0);
            if (res) {
                v.push_back(res);
            }
        }
    }
    sort(v.begin(), v.end());
    printf("%d\n", v.size());
    vector <int>::iterator iter;
    for (iter = v.begin(); iter != v.end(); iter++) {
        printf("%d\n", *iter);
    }

    return 0;
}