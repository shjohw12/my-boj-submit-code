#include <stdio.h>
#include <map>
using namespace std;

#define idxtorow(idx) ( ((idx)-1) / (n) + 1 )
#define idxtocol(idx) ( ((idx)-1) % (n) + 1 )
#define rowcoltoidx(row, col) ( ((row)-1) * (n) + (col) )
#define abs(x) ( ((x) > 0) ? (x) : (-(x)) )

int n, w;
pair <int, int> P[1001];
map < pair <int, int>, pair <int, int> > M[1001];

int f(int seq, int dist, int idx1, int idx2)
{
    if (seq > w) return dist;
    map < pair <int, int>, pair <int, int> > m = M[seq];
    if (m.find(make_pair(idx1, idx2)) != m.end()) return dist + m[make_pair(idx1, idx2)].first;
    if (m.find(make_pair(idx2, idx1)) != m.end()) {
        int val = m[make_pair(idx2, idx1)].first;
        M[seq][make_pair(idx1, idx2)] = make_pair(val, 0);
        return dist + val;
    }

    pair <int, int> p = P[seq];
    int currow = p.first, curcol = p.second;
    int row1 = idxtorow(idx1), col1 = idxtocol(idx1);
    int row2 = idxtorow(idx2), col2 = idxtocol(idx2);
    int d1 = abs(currow-row1) + abs(curcol-col1);
    int d2 = abs(currow-row2) + abs(curcol-col2);
    int r1 = f(seq+1, dist+d1, rowcoltoidx(currow, curcol), idx2);
    int r2 = f(seq+1, dist+d2, idx1, rowcoltoidx(currow, curcol));
    if (r1 < r2) {
        M[seq][make_pair(idx1, idx2)] = make_pair(r1 - dist, 1);
        return r1;
    }
    else {
        M[seq][make_pair(idx1, idx2)] = make_pair(r2 - dist, 2);
        return r2;
    }
}

int main()
{
    scanf("%d %d", &n, &w);
    for (int i = 1; i <= w; i++) {
        int a, b;
        scanf(" %d %d", &a, &b);
        P[i] = make_pair(a, b);
    }
    printf("%d\n", f(1, 0, 1, n*n));
    int idx1 = 1;
    int idx2 = n*n;
    bool rev = false;
    for (int i = 1; i <= w; i++) {
        pair <int, int> p = P[i];
        map < pair <int, int>, pair <int, int> > m = M[i];
        pair <int, int> mp;
        if (rev) mp = m[make_pair(idx2, idx1)];
        else mp = m[make_pair(idx1, idx2)];

        bool mov;
        if (mp.second == 1) mov = rev ? true : false;
        else if (mp.second == 2) mov = rev ? false : true;
        else {
            if (rev) mp = m[make_pair(idx1, idx2)];
            else mp = m[make_pair(idx2, idx1)];
            rev ^= true;
            if (mp.second == 1) mov = rev ? true : false;
            else mov = rev ? false : true;
        }
        if (mov) {
            idx2 = rowcoltoidx(p.first, p.second);
            printf("2\n");
        }
        else {
            idx1 = rowcoltoidx(p.first, p.second);
            printf("1\n");
        }
    }
    return 0;
}