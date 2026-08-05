#include <stdio.h>
using namespace std;
#define N 100001
int size[N];
int height[N];
bool fin[N];
int main()
{
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int t;
        scanf(" %d", &t);
        size[i] = t;
        height[i] = t;
        for (int j = 1; j < i; j++) {
            if (fin[j]) continue;
            if (height[j] > t) {
                height[j] = t;
                fin[i] = true;
            }
            int w = (i-j+1) * height[j];
            if (w > size[j]) size[j] = w;
        }
    }
    int res = size[1];
    for (int i = 2; i <= n; i++) {
        if (size[i] > res) res = size[i];
    }
    printf("%d", res);
    return 0;
}