#include <stdio.h>
#include <stdlib.h>
using namespace std;

struct node {
    int idx;
    node* left;
    node* right;
};

int A[100001];
node* minRoot = NULL;
node* maxRoot = NULL;

void initMin(int l, int r, node** curNode)
{
    if (l > r) return;

    int minIdx = l;
    int minValue = A[l];

    for (int i = l+1; i <= r; i++) {
        int curValue = A[i];
        if (curValue < minValue) {
            minValue = curValue;
            minIdx = i;
        }
    }
    node *newNode = (node*)malloc(sizeof(node));
    newNode -> idx = minIdx;
    newNode -> left = NULL;
    newNode -> right = NULL;
    *curNode = newNode;
    initMin(l, minIdx - 1, &((*curNode) -> left));
    initMin(minIdx + 1, r, &((*curNode) -> right));
}

void initMax(int l, int r, node** curNode)
{
    if (l > r) return;

    int maxIdx = l;
    int maxValue = A[l];

    for (int i = l+1; i <= r; i++) {
        int curValue = A[i];
        if (curValue > maxValue) {
            maxValue = curValue;
            maxIdx = i;
        }
    }
    node *newNode = (node*)malloc(sizeof(node));
    newNode -> idx = maxIdx;
    newNode -> left = NULL;
    newNode -> right = NULL;
    *curNode = newNode;
    initMax(l, maxIdx - 1, &((*curNode) -> left));
    initMax(maxIdx + 1, r, &((*curNode) -> right));
}

int findIdx(int l, int r, node* curNode)
{
    int curIdx = curNode -> idx;
    if (l > curIdx) return findIdx(l, r, curNode -> right);
    if (r < curIdx) return findIdx(l, r, curNode -> left);
    return curIdx;
}

int main()
{
    int n, m;
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) {
        scanf(" %d", A+i);
    }
    initMin(1, n, &minRoot);
    initMax(1, n, &maxRoot);
    while (m--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        printf("%d %d\n", A[findIdx(a, b, minRoot)], A[findIdx(a, b, maxRoot)]);
    }

    return 0;
}