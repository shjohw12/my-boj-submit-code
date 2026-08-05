#include <stdio.h>
#include <vector>
#include <memory.h>
using namespace std;

int n, m, t;
int A[50][51];
int main()
{
    scanf("%d %d %d", &n, &m, &t);
    for (int i = 0; i < n; i++) {
        int *p = A[i];
        for (int j = 0; j < m; j++) {
            scanf(" %d", p+j);
        }
    }
    while (t--) {
        int x, d, k;
        scanf(" %d %d %d", &x, &d, &k);
        for (int i = 0; i < n; i++) A[i][m] = A[i][0];
        for (int i = x-1; i < n; i += x) {
            int T[50];
            if (d == 0) {
                for (int j = 0; j < m; j++) {
                    int idx = (j + k) % m;
                    T[idx] = A[i][j];
                }
            }
            else {
                for (int j = 0; j < m; j++) {
                    int idx = j - k;
                    if (idx < 0) idx = m - (-idx % m);
                    T[idx] = A[i][j];
                }
            }
            memcpy(A[i], T, sizeof(int)*m);
            A[i][m] = A[i][0];
        }
        bool adj = false;
        vector < pair <int, int> > v;
        double sum = 0;
        int num = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (A[i][j] == 0) continue;
                if (A[i][j] == A[i][j+1]) {
                    adj = true;
                    v.push_back(make_pair(i, j));
                    v.push_back(make_pair(i, j+1));
                    if (j == m-1) v.push_back(make_pair(i, 0));
                }
                else {
                    sum += A[i][j];
                    num++;
                }
            }
            if (i == n-1) break;
            for (int j = 0; j < m; j++) {
                if (A[i][j] == 0) continue;
                if (A[i][j] == A[i+1][j]) {
                    adj = true;
                    v.push_back(make_pair(i, j));
                    v.push_back(make_pair(i+1, j));
                }
            }
        }
        if (adj) {
            vector < pair <int, int> >::iterator iter;
            for (iter = v.begin(); iter != v.end(); iter++) {
                A[iter->first][iter->second] = 0;
            }
        }
        else {
            double avg = sum / (double(num));
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < m; j++) {
                    int value = A[i][j];
                    if (value == 0) continue;
                    if (value > avg) {
                        A[i][j] = value - 1;
                    }
                    else if (value < avg) {
                        A[i][j] = value + 1;
                    }
                }
            }
        }
    }
    int res = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) res += A[i][j];
    }
    printf("%d", res);
    return 0;
}