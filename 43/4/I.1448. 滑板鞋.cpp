#include<iostream>
using namespace std;
const int N=4e5+10;
long long pow_arr[73],f[N][73],n,m,x,y;
int main(){
	scanf("%lld%lld",&n,&m);
	for(int i=1;i<=n;i++){
		scanf("%lld",&f[i][0]);
	}
	pow_arr[0]=1;
	for(int i=1;i<=70;i++)pow_arr[i]=pow_arr[i-1]<<1;
	for(int i=1;i<=70;i++){
		for(int j=1;j<=n;j++){
			f[j][i]=f[f[j][i-1]][i-1];
		}
	}
	for(int i=0;i<m;i++){
		scanf("%lld%lld",&x,&y);
		for(int j=70;j>=0;j--){
			if(pow_arr[j]&y)x=f[x][j];
		}
		printf("%lld\n",x);
	}
}
