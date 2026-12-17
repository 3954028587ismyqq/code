#include<bits/stdc++.h>
using namespace std;


long long n, m, x, y, xx, yy,a[1010][1010],sum[1010][1010];
char c;
long long f(long long x,long long y){
	if(x<=n && y<=n)
		return sum[x][y];
	else
		return (x/n)*(y/n)*sum[n][n]+(y/n)*sum[x%n][n]+(x/n)*sum[n][y%n]+sum[x%n][y%n];
}
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n; j++){
			cin>>c;
			if(c=='w')
				a[i][j]=0;
			else
				a[i][j]=1;
			sum[i][j]=sum[i-1][j]+sum[i][j-1]-sum[i-1][j-1]+a[i][j];
		}
	}
	while(m--){
		cin>>x>>y>>xx>>yy;
		x++,y++,xx++,yy++;
		cout<<f(xx,yy)-f(xx,y-1)-f(x-1,yy)+f(x-1,y-1)<<endl;
	}
	return 0;
}
