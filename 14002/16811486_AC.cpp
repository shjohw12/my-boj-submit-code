#include <stdio.h>
#include <vector>
using namespace std;

typedef vector<int> vec;
vec A[1001];
int B[1001];

int main()
{
    int n;
    scanf("%d", &n);

    for (int i = 1; i <= n; i++) {
        int t;
        scanf("%d", &t);
        A[i].push_back(t);
        B[i] = t;
    }

    for (int i = 1; i < n; i++) {
        for (int j = i + 1; j <= n; j++) {
            vec v1 = A[i];
            int v1_size = v1.size();
            int prev = B[i];
            vec v2 = A[j];
            int v2_size = v2.size();
            int cur = B[j];
            if ((cur > prev) && (v1_size + 1 > v2_size)) {
                v1.push_back(cur);
                A[j] = v1;
            }
        }
    }

    int max_idx = 1;
    int max_size = A[1].size();

    for (int i = 2; i <= n; i++) {
        int cur_size = A[i].size();
        if (cur_size > max_size) {
            max_idx = i;
            max_size = cur_size;
        }
    }

    printf("%d\n", max_size);

    for (int i = 0; i < max_size; i++) {
        printf("%d ", A[max_idx][i]);
    }

    return 0;
}