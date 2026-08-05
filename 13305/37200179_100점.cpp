#include <iostream>
#include <limits.h>
using namespace std;

int dist[100001];		//d[i] = i~i+1도시사이의 거리
int oil[100001];
int N,minimum;
long long ans;

int main(){
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
	cin >> N;
	for(int i=0;i<N-1;i++)	// 도시간 거리
		cin >> dist[i];
	for(int i=0;i<N;i++)	// 각 도시별 기름가격
		cin >> oil[i];

	ans = (long long)oil[0] * dist[0];
	minimum = oil[0];
	for(int i=1;i<N-1;i++){
		minimum = (minimum < oil[i]) ? minimum : oil[i];
        // 아래 행을 수정했습니다!
		ans += (long long)minimum * dist[i];
	}

	cout << ans << "\n"; // 최소비용
}
