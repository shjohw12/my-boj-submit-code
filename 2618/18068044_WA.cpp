#include <stdio.h>
#include <utility>
using namespace std;

#define abs(x) ( ((x) > 0) ? (x) : (-(x)) )

int A[1000][1000];
bool B[1000][1000];
pair <int, int> P[1001];
int n, w;

int f(int seq, int loc, int dist)
{
    if (seq == w) return dist;
    if (A[seq][loc]) return dist + A[seq][loc];

    pair <int, int> cp = P[seq], np = P[seq+1];
    int mov = abs(np.first - cp.first) + abs(np.second - cp.second);
    int r1 = f(seq + 1, loc, dist + mov);
    cp = P[loc];
    mov = abs(np.first - cp.first) + abs(np.second - cp.second);
    int r2 = f(seq + 1, seq, dist + mov);
    if (r1 < r2) {
        A[seq][loc] = r1 - dist;
        return r1;
    }
    else {
        A[seq][loc] = r2 - dist;
        B[seq][loc] = true;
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
    P[0] = make_pair(1, 1);
    P[w+1] = make_pair(n, n);
    pair <int, int> p = P[1];
    int r1 = f(1, 0, abs(p.first - n) + abs(p.second - n));
    int r2 = f(1, w+1, abs(p.first - 1) + abs(p.second - 1));
    int c1, c2, res;
    if (r1 < r2) { // c2 move
        c1 = 0;
        c2 = 1;
        printf("%d\n%d", r1, 2);
    }
    else { // c1 move
        c1 = 1;
        c2 = w+1;
        printf("%d\n%d", r2, 1);
    }
    for (int i = 1; i < w; i++) {
        if (c1 == i) {
            if (B[i][c2]) { // c2 move
                printf("\n%d", 2);
                c2 = i + 1;
            }
            else { // c1 move
                printf("\n%d", 1);
                c1 = i + 1;
            }
        }
        else { // c2 == i
            if (B[i][c1]) { // c1 move
                printf("\n%d", 1);
                c1 = i + 1;
            }
            else { // c2 move
                printf("\n%d", 2);
                c2 = i + 1;
            }
        }
    }
    return 0;
}