#include <stdio.h>
#include <memory.h>
#include <vector>
#include <algorithm>
using namespace std;

struct line {
    int first;
    int second;
    int value;
};

bool cmp(const line &l1, const line &l2)
{
    if (l1.value < l2.value) return true;
    else return false;
}

int A[11][11];
int V[6][6];
int n, m;
vector < pair <int, int> > island[6];
vector <line> br;
int isl_num = 0;
bool cycle;

void find_island(int row, int col)
{
    if (A[row][col] < 1) return;
    A[row][col] = -1;
    island[isl_num].push_back(make_pair(row, col));
    find_island(row - 1, col);
    find_island(row + 1, col);
    find_island(row, col - 1);
    find_island(row, col + 1);
}

void is_cycle(int cur, int prev, int org)
{
    if (cur == org) {
        cycle = true;
        return;
    }
    for (int i = 0; i < isl_num; i++) {
        if (i == prev) continue;
        if (V[cur][i]) is_cycle(i, cur, org);
    }
}

int main()
{
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            getchar();
            char c = getchar();
            if (c == '1') A[i][j] = 1;
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (A[i][j] > 0) {
                find_island(i, j);
                isl_num++;
            }
        }
    }

    for (int i = 0; i < isl_num - 1; i++) {
        vector < pair <int, int> > v1 = island[i];
        for (int j = i+1; j < isl_num; j++) {
            vector < pair <int, int> > v2 = island[j];
            vector < pair <int, int> > :: iterator it1;
            for (it1 = v1.begin(); it1 != v1.end(); it1++) {
                pair <int, int> p1 = *it1;
                int row1 = p1.first;
                int col1 = p1.second;
                vector < pair <int, int> > :: iterator it2;
                for (it2 = v2.begin(); it2 != v2.end(); it2++) {
                    pair <int, int> p2 = *it2;
                    int row2 = p2.first;
                    int col2 = p2.second;
                    if (row1 == row2) {
                        int start, end;
                        if (col1 > col2) {
                            start = col2;
                            end = col1;
                        }
                        else {
                            start = col1;
                            end = col2;
                        }
                        if (end - start == 2) continue;
                        int k;
                        for (k = start + 1; k < end; k++) {
                            if (A[row1][k]) break;
                        }
                        if (k == end) {
                            int v = end - start - 1;
                            if ( (!V[i][j]) || (V[i][j] > v) ) V[i][j] = v;
                        }
                    }
                    else if (col1 == col2) {
                        int start, end;
                        if (row1 > row2) {
                            start = row2;
                            end = row1;
                        }
                        else {
                            start = row1;
                            end = row2;
                        }
                        if (end - start == 2) continue;
                        int k;
                        for (k = start + 1; k < end; k++) {
                            if (A[k][col1]) break;
                        }
                        if (k == end) {
                            int v = end - start - 1;
                            if ( (!V[i][j]) || (V[i][j] > v) ) V[i][j] = v;
                        }
                    }
                }
            }
        }
    }

    for (int i = 0; i < isl_num - 1; i++) {
        for (int j = i+1; j < isl_num; j++) {
            if (V[i][j]) {
                line l;
                l.first = i;
                l.second = j;
                l.value = V[i][j];
                br.push_back(l);
            }
        }
    }

    sort(br.begin(), br.end(), cmp);
    vector <line> :: iterator iter;
    int res = 0;
    int con = 0;
    memset(V, 0, sizeof(int) * 36);
    for (iter = br.begin(); iter != br.end(); iter++) {
        line l = *iter;
        V[l.first][l.second] = 1;
        V[l.second][l.first] = 1;
        cycle = false;
        for (int i = 0; i < isl_num; i++) {
            if (V[l.first][i]) is_cycle(i, l.first, l.first);
        }
        if (cycle) {
            V[l.first][l.second] = 0;
            V[l.second][l.first] = 0;
            continue;
        }
        con++;
        res += l.value;
        if (con == isl_num - 1) {
            printf("%d", res);
            return 0;
        }
    }
    printf("-1");
    return 0;
}