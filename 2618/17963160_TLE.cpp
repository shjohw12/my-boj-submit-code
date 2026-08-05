#include <stdio.h>
#include <map>
using namespace std;

#define idxtorow(idx) ( ((idx)-1) / (n) + 1 )
#define idxtocol(idx) ( ((idx)-1) % (n) + 1 )
#define rowcoltoidx(row, col) ( ((row)-1) * (n) + (col) )
#define abs(x) ( ((x) > 0) ? (x) : (-(x)) )

int n, w;
pair <int, int> P[1001];
map < pair <int, int>, int > M[1001];
bool A[1001];

int f(int seq, int dist, int idx1, int idx2)
{
    if (seq > w) return dist;
    map < pair <int, int>, int > m = M[seq];
    if (m.find(make_pair(idx1, idx2)) != m.end()) return m[make_pair(idx1, idx2)];

    pair <int, int> p = P[seq];
    int currow = p.first, curcol = p.second;
    int row1 = idxtorow(idx1), col1 = idxtocol(idx1);
    int row2 = idxtorow(idx2), col2 = idxtocol(idx2);

    int d1 = f(seq+1, dist+abs(currow-row1)+abs(curcol-col1), rowcoltoidx(currow, curcol), idx2);
    int d2 = f(seq+1, dist+abs(currow-row2)+abs(curcol-col2), idx1, rowcoltoidx(currow, curcol));
    if (d1 < d2) {
        A[seq] = false;
        return m[make_pair(idx1, idx2)] = d1;
    }
    else {
        A[seq] = true;
        return m[make_pair(idx1, idx2)] = d2;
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
    for (int i = 1; i <= w; i++) {
        printf("%d\n", A[i]+1);
    }
    return 0;
}