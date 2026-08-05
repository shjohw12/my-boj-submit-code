using namespace std;

#include <stdio.h>
#include <map>

char tree[70000000];
map <char, int> m;

void preorder(int n)
{
    if (!tree[n]) return;
    printf("%c", tree[n]);
    preorder(n * 2);
    preorder(n * 2 + 1);
}

void inorder(int n)
{
    if (!tree[n]) return;
    inorder(n * 2);
    printf("%c", tree[n]);
    inorder(n * 2 + 1);
}

void postorder(int n)
{
    if (!tree[n]) return;
    postorder(n * 2);
    postorder(n * 2 + 1);
    printf("%c", tree[n]);
}

int main() {
    int N;
    scanf("%d", &N);
    tree[1] = 'A';
    m['A'] = 1;

    while (N--) {
        getchar();
        char t1, t2, t3;
        scanf("%c %c %c", &t1, &t2, &t3);
        int idx = m[t1];
        if (t2 != '.') {
            tree[idx * 2] = t2;
            m[t2] = idx * 2;
        }
        if (t3 != '.') {
            tree[idx * 2 + 1] = t3;
            m[t3] = idx * 2 + 1;
        }
    }
    preorder(1);
    printf("\n");
    inorder(1);
    printf("\n");
    postorder(1);

    return 0;
}