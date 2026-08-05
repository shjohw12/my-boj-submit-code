#include <stdio.h>
using namespace std;

int P[16][16];
int A[16][10][65536];
bool B[16][10][65536];
int n;

int power_2(int k)
{
    if (k == 1) return 2;
    return power_2((k/2)) * power_2(k - (k/2));
}

int f(int art, int price, int status)
{
    int num = 0;
    for (int i = 1; i <= n; i++) {
        if (status & power_2(i)) num++;
    }
    if (A[art][price][status]) return A[art][price][status];
    if (B[art][price][status]) return A[art][price][status] = num;
    B[art][price][status] = true;
    bool fin = true;
    int max = 1;
    for (int i = 1; i <= n; i++) {
        if (i == art) continue;
        if (P[art][i] >= price) {
            fin = false;
            int v;
            if (status & power_2(i)) {
                v = f(i, P[art][i], status);
                if (v > max) max = v;
            }
            else {
                v = f(i, P[art][i], status | power_2(i));
                if (v > max) max = v;
            }
        }
    }
    if (fin) {
        int num = 0;
        for (int i = 1; i <= n; i++) {
            if (status & power_2(i)) num++;
        }
        return A[art][price][status] = num;
    }
    return A[art][price][status] = max;
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        getchar();
        for (int j = 1; j <= n; j++) {
            char c = getchar();
            P[i][j] = c - '0';
        }
    }
    printf("%d", f(1, 0, 2));
    return 0;
}