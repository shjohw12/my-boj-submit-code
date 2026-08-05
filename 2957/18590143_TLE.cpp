#include <stdio.h>
using namespace std;
#define SIZE 300001
#define TREE_SIZE 1000000
#define MIN(a, b) ( ((a) < (b)) ? (a) : (b) )
#define LEFT ( find(idx * 2, treeleft, half, left, half) )
#define RIGHT ( find(idx * 2 + 1, half + 1, treeright, half + 1, right) )

int A[SIZE];
int seq[SIZE];
int lev[SIZE];
int seg_tree[TREE_SIZE];
int n;

void f(int idx, int left, int right)
{
    int min = seq[right];
    int minidx = right;
    for (int i = left; i < right; i++) {
        if (seq[i] < min) {
            min = seq[i];
            minidx = i;
        }
    }
    seg_tree[idx] = minidx;
    int half = left + (right - left) / 2;
    if (left == right) return;
    f(idx * 2, left, half);
    f(idx * 2 + 1, half + 1, right);
}

int find(int idx, int treeleft, int treeright, int left, int right)
{
    if ((treeleft == left) && (treeright == right)) return seq[seg_tree[idx]];
    int half = treeleft + (treeright - treeleft) / 2;
    if (right <= half) return find(idx * 2, treeleft, half, left, right);
    if (left > half) return find(idx * 2 + 1, half + 1, treeright, left, right);
    else return MIN(LEFT, RIGHT);
}

void leveling(int idx, int treeleft, int treeright, int left, int right, int level)
{
    if (left > right) return;
    if (left == right) {
        lev[left] = level;
        return;
    }
    int v = find(idx, treeleft, treeright, left, right);
    lev[A[v]] = level;
    int half = treeleft + (treeright - treeleft) / 2;
    if (A[v] < half) {
        leveling(idx * 2, treeleft, half, left, A[v] - 1, level + 1);
        leveling(idx, treeleft, treeright, A[v] + 1, right, level + 1);
    }
    else if (A[v] > half) {
        leveling(idx, treeleft, treeright, left, A[v] - 1, level + 1);
        leveling(idx * 2 + 1, half + 1, treeright, A[v] + 1, right, level + 1);
    }
    else {
        leveling(idx * 2, treeleft, half, left, A[v] - 1, level + 1);
        leveling(idx * 2 + 1, half + 1, treeright, A[v] + 1, right, level + 1);
    }
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int t;
        scanf(" %d", &t);
        A[i] = t;
        seq[t] = i;
    }
    f(1, 1, n);
    leveling(1, 1, n, 1, n, 0);
    int c = 0;
    for (int i = 1; i <= n; i++) {
        printf("%d\n", c += lev[A[i]]);
    }
    return 0;
}