#include <stdio.h>
#include <memory.h>
#include <map>
using namespace std;
#define SIZE 501

int A[SIZE];
bool B[SIZE][SIZE];
map <int, int> M;
int main()
{
    int TC;
    scanf("%d", &TC);
    while (TC--) {
        int n;
        scanf(" %d", &n);
        for (int i = 0; i < n; i++) {
            int t;
            scanf(" %d", &t);
            A[i] = t;
            for (int j = 0; j < i; j++) B[A[j]][t] = true;
        }
        int m;
        scanf(" %d", &m);
        while (m--) {
            int a, b;
            scanf("%d %d", &a, &b);
            B[a][b] ^= true;
            B[b][a] ^= true;
        }
        bool s = true;
        for (int i = 1; i <= n; i++) {
            int cnt = 0;
            for (int j = 1; j <= n; j++) {
                if (i == j) continue;
                if (B[i][j]) cnt++;
            }
            if (M.find(n - cnt) != M.end()) {
                s = false;
                break;
            }
            else M[n - cnt] = i;
        }
        if (s) {
            for (int i = 1; i <= n; i++) printf("%d ", M[i]);
            printf("\n");
        }
        else printf("IMPOSSIBLE\n");
        M.clear();
        memset(B, false, sizeof(B));
    }
    return 0;
}