#include <bits/stdc++.h>
using namespace std;

int dp[205][205];

const int mod = 1e9;

int solve(int n, int k) {
	// base
	if (k == 1) {
		return 1;
	}
	
	// 합이 0이고, 개수는 K
	if (n == 0) {
		return 1;
	}
	
	// cache
	if (dp[n][k] != -1) {
		return dp[n][k];
	}
	
	int res = 0;
	
	for (int i=0; i<=n; i++) {
		res += solve(i, k-1)  % mod;
		res %= mod;
	}
	
	dp[n][k] = res;
	
	return res;
}

int main() {
	int n,k; cin>>n>>k;
	
	memset(dp, -1, sizeof(dp));
	
	cout<<solve(n,k)<<'\n';
	return 0;
}