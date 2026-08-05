#include <stdio.h>
#include <map>
using namespace std;

int s, m, n;
int A[1000][1000];
int B[1000][1000];
map <int, int> MA;
map <int, int> MB;
int main()
{
    scanf("%d %d %d", &s, &m, &n);
    for (int i = 0; i < m; i++) {
        int p;
        scanf(" %d", &p);
        A[i][i] = p;
        for (int j = 0; j < i; j++) A[j][i] = A[j][i-1] + p;
        for (int j = 0; j < i; j++) A[i+1][j] = A[i][j] - p;
    }
    int all = A[0][m-1];
    for (int i = 1; i < m; i++) {
        for (int j = 0; j < i-1; j++) A[i][j] += all;
    }
    for (int i = 0; i < n; i++) {
        int p;
        scanf(" %d", &p);
        B[i][i] = p;
        for (int j = 0; j < i; j++) B[j][i] = B[j][i-1] + p;
        for (int j = 0; j < i; j++) B[i+1][j] = B[i][j] - p;
    }
    all = B[0][n-1];
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i-1; j++) B[i][j] += all;
    }
    for (int i = 0; i < m; i++) {
        for (int j = i; j < m + i; j++) {
            int cur = A[i][j % m];
            if (cur == 0) continue;
            if (cur > s) break;
            if (MA.find(cur) == MA.end()) MA[cur] = 1;
            else MA[cur]++;
            if (cur == s) break;
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n + i; j++) {
            int cur = B[i][j % n];
            if (cur == 0) continue;
            if (cur > s) break;
            if (MB.find(cur) == MB.end()) MB[cur] = 1;
            else MB[cur]++;
            if (cur == s) break;
        }
    }
    int res = 0;
    if (MA.find(s) != MA.end()) res += MA[s];
    if (MB.find(s) != MB.end()) res += MB[s];
    for (int i = 1; i < s; i++) {
        int a, b;
        if (MA.find(i) == MA.end()) continue;
        else a = MA[i];
        if (MB.find(s-i) == MB.end()) continue;
        else b = MB[s-i];
        res += a*b;
    }
    printf("%d", res);
    return 0;
}