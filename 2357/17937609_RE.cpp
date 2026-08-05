#include <stdio.h>
#include <utility>
using namespace std;
#define MIN 1
#define MAX 1000000000

pair <int, int> segtree[200001];
int A[100001];
int n, m;
int resmin, resmax;

void f(int treeidx, int left, int right, int minidx, int maxidx)
{
    if (left > right) return;
    if ( (minidx < left) || (minidx > right) ) {
        int minvalue = A[left];
        minidx = left;
        for (int i = left+1; i <=right; i++) {
            if (A[i] < minvalue) {
                minvalue = A[i];
                minidx = i;
            }
        }
    }
    if ( (maxidx < left) || (maxidx > right) ) {
        int maxvalue = A[left];
        maxidx = left;
        for (int i = left+1; i <= right; i++) {
            if (A[i] > maxvalue) {
                maxvalue = A[i];
                maxidx = i;
            }
        }
    }
    segtree[treeidx].first = minidx;
    segtree[treeidx].second = maxidx;
    if (left == right) return;
    int half = left + (right - left) / 2;
    f(treeidx*2, left, half, minidx, maxidx);
    f(treeidx*2+1, half+1, right, minidx, maxidx);
}

void g(int treeidx, int left, int right, int a, int b)
{
    if ((left >= a) && (right <= b)) {
        pair <int, int> p = segtree[treeidx];
        int curmin = A[p.first];
        int curmax = A[p.second];
        if (curmin < resmin) resmin = curmin;
        if (curmax > resmax) resmax = curmax;
    }
    else {
        int half = left + (right - left) / 2;
        if (b <= half) {
            g(treeidx*2, left, half, a, b);
        }
        else if (a > half) {
            g(treeidx*2+1, half+1, right, a, b);
        }
        else {
            g(treeidx*2, left, half, a, b);
            g(treeidx*2+1, half+1, right, a, b);
        }
    }
}

int main()
{
    scanf("%d %d", &n, &m);
    scanf(" %d", A+1);
    int max = A[1];
    int min = A[1];
    int maxidx = 1;
    int minidx = 1;
    for (int i = 2; i <= n; i++) {
        int t;
        scanf(" %d", &t);
        if (t > max) {
            max = t;
            maxidx = i;
        }
        else if (t < min) {
            min = t;
            minidx = i;
        }
        A[i] = t;
    }
    f(1, 1, n, minidx, maxidx);

    while (m--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        resmin = MAX;
        resmax = MIN;
        g(1, 1, n, a, b);
        printf("%d %d\n", resmin, resmax);
    }
    return 0;
}