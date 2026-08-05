#include <stdio.h>
#include <stack>

using namespace std;

struct data {
    int idx;
    int value;
};

stack<data> s;
int A[1000001];

int main()
{
    int n;
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        int a;
        scanf("%d", &a);

        data d;

        while ((!s.empty()) && ((d = s.top()).value < a)) {
            s.pop();
            A[d.idx] = a;
        }

        d.idx = i;
        d.value = a;
        s.push(d);
    }

    for (int i = 0; i < n; i++) {
        int a = A[i];
        if (a) printf("%d ", a);
        else printf("-1 ");
    }

    return 0;
}