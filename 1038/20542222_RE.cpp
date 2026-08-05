#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;

int A[11][10];
int main() {
    int n;
    scanf("%d", &n);
    n++;
    for (int i = 0; i < 10; i++) A[1][i] = 1;
    for (int i = 2; i < 10; i++) {
        A[i][i-1] = 1;
        for (int j = i; j <= 10; j++) {
            A[i][j] = A[i-1][j-1] + A[i][j-1];
        }
    }
    for (int i = 1; i <= 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (n - A[i][j] <= 0) {
                printf("%d", j);
                for (i -= 1; i > 0; i--) {
                    for (int j = 0; j < 10; j++) {
                        if (n - A[i][j] > 0) {
                            n -= A[i][j];
                        }
                        else {
                            printf("%d", j);
                            break;
                        }
                    }
                }
                return 0;
            }
            else n -= A[i][j];
        }
    }
    printf("-1");
    return 0;
}