#include <stdio.h>
#include <vector>
using namespace std;

bool A[101][101];
int res = 0;
int main()
{
    int n;
    scanf("%d", &n);
    while (n--) {
        int x, y, d, g;
        scanf(" %d %d %d %d", &x, &y, &d, &g);
        vector <int> v;
        v.push_back(d);
        if (g != 0) v.push_back((d+1)%4);
        for (int i = 0; i < g - 1; i++) {
            int size = v.size();
            for (int i = size - 1; i >= size/2; i--) {
                v.push_back((v[i]+1)%4);
            }
            for (int i = size/2; i < size; i++) {
                v.push_back(v[i]);
            }
        }
        vector <int>::iterator iter;
        for (iter = v.begin(); iter != v.end(); iter++) {
            A[y][x] = true;
            int dir = *iter;
            printf("%d %d\n", x, y);
            switch (dir) {
                case 0:
                    x++;
                    break;
                case 1:
                    y--;
                    break;
                case 2:
                    x--;
                    break;
                case 3:
                    y++;
                    break;
            }
        }
        A[y][x] = true;
    }

    for (int i = 0; i < 101; i++) {
        for (int j = 0; j < 101; j++) {
            if ((A[i][j]) && (A[i][j+1])
            && (A[i+1][j]) && (A[i+1][j+1])) res++;
        }
    }
    printf("%d", res);
    return 0;
}