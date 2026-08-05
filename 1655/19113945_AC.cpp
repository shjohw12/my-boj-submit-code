#include <bits/stdc++.h>
using namespace std;
#define Rep(i, x, y) for (int i = x; i <= y; i++)
const int Size = 2e4+1;

priority_queue < int, vector <int>, less <int> > leftHeap;
priority_queue < int, vector <int>, greater <int> > rightHeap;

int A[Size];
int main() {
    int n;
    scanf("%d", &n);
    int mid;
    scanf(" %d", &mid);
    printf("%d\n", mid);
    Rep(i, 1, n - 1) {
        int cur;
        scanf(" %d", &cur);
        if (i % 2 == 0) { // even -> odd
            if (cur <= mid) leftHeap.push(cur);
            else {
                rightHeap.push(cur);
                leftHeap.push(mid);
                mid = rightHeap.top();
                rightHeap.pop();
            }
        }
        else {
            if (mid <= cur) rightHeap.push(cur);
            else {
                leftHeap.push(cur);
                rightHeap.push(mid);
                mid = leftHeap.top();
                leftHeap.pop();
            }
        }
        printf("%d\n", mid);
    }
    return 0;
}