#include <bits/stdc++.h>
using namespace std;


int main(){
	int n,x,t,sum=0;
	cin>>n>>x;
	for(int i=0;i<n;i++){
		cin>>t;
		if(t <= x){
			sum+=t;
		}
	}
	cout<<sum<<endl;
	return 0;
}
