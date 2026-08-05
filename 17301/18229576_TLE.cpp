#include <stdio.h>
using namespace std;
#define SIZE (100000)
#define R (1000000007)

// N : 1
// C : 2
// C-N : 3
// N-C : 4
int A[SIZE];
bool visited[SIZE];
long long dp[SIZE];
int n;
long long res = 0;

int caldp(int k)
{
    if (dp[k]) return dp[k];
    return dp[k] = (((caldp(k - 1) + 1) % R) * k) % R;
}

void f(int idx, int nc, int len)
{
    visited[idx] = true;
    if (nc == 4) {
        res = (res + 1) % R;
        res = (res + caldp(len)) % R;
        visited[idx] = false;
        return;
    }
    if (len == 0) {
        visited[idx] = false;
        return;
    }
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            int next = A[i];
            int tnc = nc;
            if (next != nc) {
                if ((next == 4) || (nc == 1)) tnc = 4;
                else {
                    if (nc == 2) tnc = 3;
                    else {
                        if (next == 2) tnc = 4;
                    }
                }
            }
            f(i, tnc, len-1);
        }
    }
    visited[idx] = false;
}

int main()
{
    dp[1] = 1;
    scanf("%d ", &n);
    for (int i = 0; i < n; i++) {
        char c;
        int nc = 0;
        while ((c = getchar()) != '\n') {
            if (nc == 4) continue;
            if (c == 'N') {
                switch (nc) {
                    case 0:
                        nc = 1;
                        break;
                    case 2:
                        nc = 3;
                        break;
                }
            }
            else if (c == 'C') {
                switch (nc) {
                    case 0:
                        nc = 2;
                        break;
                    case 1:
                        nc = 4;
                        break;
                    case 3:
                        nc = 4;
                        break;
                }
            }
        }
        A[i] = nc;
    }
    for (int i = 0; i < n; i++) f(i, A[i], n-1);
    printf("%d", res);
    return 0;
}