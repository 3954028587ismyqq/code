#include <bits/stdc++.h>
using namespace std;


const int N = 200005;
const int M = 11;
int n, m,f[N][M];
string s,t;
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>n>>m>>s>>t;
    s = ' '+s,t = ' '+t;
	f[0][0] = 1;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=m;++j){
			if(s[i]==t[j])f[i][j] |= f[i-1][j-1] | f[i-1][m];
		}
		for(int j=1;j<=m;j++){
			if(s[i]==t[1])f[i][1] |= f[i-1][j];
		}
	}
	if(f[n][m]==1){
		cout<<"Yes"<<endl;
	}else{
		cout<<"No"<<endl;
	}
	return 0;
}
