#define ll long long
#define mod 1000000007
#include <iostream>
using namespace std;


char arr[3005][3005];
ll Evalue[3002][3002];
ll Svalue[3002][3002];
ll Mvalue[3002][3002];

int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	int N, M;
	cin >> N >> M;
	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= M; j++) {
			cin >> arr[i][j];
		}
	}


	for (int i = 1; i <= N; i++) { //각 배열에 E 채우기
		for (int j = 1; j <= M; j++) {
			Evalue[i][j] = (ll)(Evalue[i - 1][j] - Evalue[i - 1][j - 1] + mod ) % mod + Evalue[i][j - 1] ;
			if (arr[i][j] == 'E') Evalue[i][j]++;
			Evalue[i][j] %= mod;
		}
	}

	for (int i = 1; i <= N; i++) { // 각 배열에 S채우기
		for (int j = 1; j <= M; j++) {
			Svalue[i][j] = (ll)(Svalue[i - 1][j] - Svalue[i - 1][j - 1] + mod ) % mod + Svalue[i][j - 1] ;
			if (arr[i][j] == 'S') Svalue[i][j] += Evalue[i][j];
			Svalue[i][j] %= mod;
		}
	}

	for (int i = 1; i <= N; i++) {//각 배열에 M채우기
		for (int j = 1; j <= M; j++) {
			Mvalue[i][j] = (ll)(Mvalue[i - 1][j] - Mvalue[i - 1][j - 1] + mod ) % mod + Mvalue[i][j - 1] ;
			Mvalue[i][j] %= mod;
			if (arr[i][j] == 'M') Mvalue[i][j] += Svalue[i][j];
			Mvalue[i][j] %= mod;

		}
	}

	cout << Mvalue[N][M] % mod << "\n";
	return 0;
}