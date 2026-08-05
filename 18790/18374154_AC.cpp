#include <stdio.h>
#include <stdlib.h>
using namespace std;
#define SIZE 501
#define MIN(x, y) ( ((x) < (y)) ? (x) : (y) )

int A[SIZE];
int B[SIZE];
bool C[SIZE][SIZE][SIZE];
int n;
int zero;

void f(int sum, int seq, int num)
{
    if (C[sum % n][seq][num]) return;
    if (num > n) return;
    if ((num + zero >= n) && (sum % n == 0)) {
        for (int i = 1; i < seq; i++) {
            int lim = B[i];
            while (lim--) printf("%d ", i);
        }
        n -= num;
        while (n--) printf("0 ");
        exit(0);
    }
    if ((num == n) || (seq == n)) return;
    int lim = A[seq];
    for (int i = 0; i <= lim; i++) {
        B[seq] = i;
        f(sum + i*seq, seq + 1, num + i);
    }
    C[sum % n][seq][num] = true;
}

int main()
{
    scanf("%d", &n);
    int lim = n*2 - 1;
    for (int i = 0; i < lim; i++) {
        int t;
        scanf(" %d", &t);
        A[t]++;
    }
    for (int i = 0; i < n; i++) {
        if (A[i] >= n) {
            while (n--) printf("%d ", i);
            exit(0);
        }
    }
    zero = A[0];
    f(0, 1, 0);
    printf("-1");
    return 0;
}