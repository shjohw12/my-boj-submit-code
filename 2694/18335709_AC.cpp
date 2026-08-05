#include <stdio.h>
#include <math.h>
#include <vector>
using namespace std;

vector <int> v;
int A[10001];
int main()
{
    int TC;
    scanf("%d", &TC);
    while (TC--) {
        int m;
        scanf(" %d", &m);
        int sum = 0;
        for (int i = 0; i < m; i++) {
            int t;
            scanf(" %d", &t);
            A[i] = t;
            sum += t;
        }
        int lim = sqrt(sum);
        bool s = false;
        for (int i = 1; i <= lim; i++) {
            if (sum % i == 0) {
                if (i*i != sum) v.push_back(sum / i);
                int segSum = 0;
                for (int j = 0; j < m; j++) {
                    segSum += A[j];
                    if (segSum > i) break;
                    else if (segSum == i) segSum = 0;
                }
                if (segSum == 0) {
                    s = true;
                    printf("%d\n", i);
                    break;
                }
            }
        }
        if (s) continue;
        while (!v.empty()) {
            int q = v.back();
            v.pop_back();
            int segSum = 0;
            bool s = true;
            for (int j = 0; j < m; j++) {
                segSum += A[j];
                if (segSum > q) break;
                else if (segSum == q) segSum = 0;
            }
            if (segSum == 0) {
                printf("%d\n", q);
                break;
            }
        }
        v.clear();
    }
    return 0;
}