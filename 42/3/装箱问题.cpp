
#include<bits/stdc++.h>
using namespace std;
int a[35],v,n;
int dfs(int start,int sum){
	if(sum>v) return 0;
	if(start>n) return sum;
	int ans=max(dfs(start+1,sum+a[start]),dfs(start+1,sum));
	return ans;
}
int main(){
	cin>>v>>n; 
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	cout<<v-dfs(1,0);
	return 0;
}



