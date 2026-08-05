#include<iostream>
 

using namespace std;
 
int m,n,sum;
int dx[]={0,0,1,-1};
int dy[]={1,-1,0,0};
int map[500][500];
int dp[500][500];

void init(){
	cin>>n>>m;
	for(int j=0;j<m;j++){
		for(int i=0;i<n;i++){
			cin>>map[i][j];
			dp[i][j]=-1;
		}
	}
}

int dfs(int x, int y){
	if(x == n-1 && y == m-1)	return 1;
	if(dp[x][y]=!-1)	return dp[x][y];
	dp[x][y]=0;
	for(int i=0;i<4;i++){
		int nx=x+dx[i];
		int ny=y+dy[i];
		if(nx>=0 && ny>=0 && nx<n && ny<m){
			if(map[nx][ny] < map[x][y]){
				dp[x][y]=dp[x][y]+dfs(nx,ny);
			}
		}
		
		
	}
	
	return dp[x][y];
}
void sol()
{
    sum = dfs(0, 0);
    cout << sum;
}



int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

	init();
	sol();
	return 0;
}