#include <stdio.h>
using namespace std;

int s, m, n;
int A[1000][1000];
int B[1000][1000];
int SA[2000001];
int SB[2000001];
int main()
{
    scanf("%d %d %d", &s, &m, &n);
    for (int i = 0; i < m; i++) {
        int p;
        scanf(" %d", &p);
        A[i][i] = p;
        for (int j = 0; j < i; j++) {
            A[j][i] = A[j][i-1] + p;
            A[i+1][j] = A[i][j] - p;
        }
    }
    int all = A[0][m-1];
    for (int i = 1; i < m; i++) {
        for (int j = 0; j < i-1; j++) A[i][j] += all;
    }
    for (int i = 0; i < n; i++) {
        int p;
        scanf(" %d", &p);
        B[i][i] = p;
        for (int j = 0; j < i; j++) {
            B[j][i] = B[j][i-1] + p;
            B[i+1][j] = B[i][j] - p;
        }
    }
    all = B[0][n-1];
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i-1; j++) B[i][j] += all;
    }
    for (int i = 0; i < m; i++) {
        int cur;
        for (int j = i; j < m; j++) {
            cur = A[i][j];
            if (cur <= s) SA[cur]++;
            if (cur >= s) break;
        }
        if (cur >= s) continue;
        for (int j = 0; j < i-1; j++) {
            cur = A[i][j];
            if (cur <= s) SA[cur]++;
            if (cur >= s) break;
        }
    }
    for (int i = 0; i < n; i++) {
        int cur;
        for (int j = i; j < n; j++) {
            cur = B[i][j];
            if (cur <= s) SB[cur]++;
            if (cur >= s) break;
        }
        if (cur >= s) continue;
        for (int j = 0; j < i-1; j++) {
            cur = B[i][j];
            if (cur <= s) SB[cur]++;
            if (cur >= s) break;
        }
    }
    int res = SA[s] + SB[s];
    int half = s / 2;
    for (int i = 1; i < half; i++) res += SA[i] * SB[s-i] + SB[i] * SA[s-i];
    if (s % 2 == 0) res += SA[half] * SB[half];
    else res += SA[half] * SB[half+1] + SB[half] * SA[half+1];
    printf("%d", res);
    return 0;
}