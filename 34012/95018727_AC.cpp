#include <bits/stdc++.h>
using namespace std;

int od[100100];

int main() {
	int n,m; cin>>n>>m;
	while (m--) {
		int a,b; cin>>a>>b;
		od[a]++;
	}
	
	int res = 0;
	
	for (int i=1; i<=n; i++) {
		if (od[i] == 1) {
			res++;
		}
	}
	
	cout<<res<<'\n';
	
	return 0;
}