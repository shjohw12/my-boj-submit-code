#include <stdio.h>
using namespace std;

int A[100][100];
int n, l, res = 0;
int main()
{
    scanf("%d %d", &n, &l);
    for (int i = 0; i < n; i++) {
        int *p = A[i];
        for (int j = 0; j < n; j++) {
            scanf(" %d", p + j);
        }
    }
    for (int i = 0; i < n; i++) {
        int cur = A[i][0];
        int seq = 1;
        bool way = true;
        for (int j = 1; j < n;) {
            int dif = A[i][j] - cur;
            if (dif == 0) {
                seq++;
                j++;
            }
            else if (dif == 1) {
                if (seq >= l) {
                    cur = A[i][j];
                    seq = 1;
                    j++;
                }
                else {
                    way = false;
                    break;
                }
            }
            else if (dif == -1) {
                cur = A[i][j];
                seq = 1;
                for (int k = 1; (k < l) && (j + k < n); k++) {
                    if (A[i][j+k] == cur) seq++;
                    else break;
                }
                if (seq < l) {
                    way = false;
                    break;
                }
                j += l;
                seq = 0;
            }
            else {
                way = false;
                break;
            }
        }
        if (way) res++;
    }
    for (int i = 0; i < n; i++) {
        int cur = A[0][i];
        int seq = 1;
        bool way = true;
        for (int j = 1; j < n;) {
            int dif = A[j][i] - cur;
            if (dif == 0) {
                seq++;
                j++;
            }
            else if (dif == 1) {
                if (seq >= l) {
                    cur = A[j][i];
                    seq = 1;
                    j++;
                }
                else {
                    way = false;
                    break;
                }
            }
            else if (dif == -1) {
                cur = A[j][i];
                seq = 1;
                for (int k = 1; (k < l) && (j + k < n); k++) {
                    if (A[j+k][i] == cur) seq++;
                    else break;
                }
                if (seq < l) {
                    way = false;
                    break;
                }
                j += l;
                seq = 0;
            }
            else {
                way = false;
                break;
            }
        }
        if (way) res++;
    }
    printf("%d", res);
    return 0;
}