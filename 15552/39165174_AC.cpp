#include<cstdio>

int main() {
		int t, a, b, ans[1000000];
		scanf("%d", &t);

		for (int i = 0; i < t; i++) {
			scanf("%d%d", &a, &b);
			ans[i] = a + b;
		}
		for (int i = 0; i < t; i++) {
				printf("%d\n", ans[i]);
		}
		return 0;
	}