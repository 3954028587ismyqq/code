#include<bits/stdc++.h>
#include<iomanip>
using namespace std;
int main(){
	int n,a;
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a;
		if(a%10<5&&a%10>0){
			a=a-a%10;
			cout<<a<<endl;
		}
		if(a%10>=5){
			a=a+(10-a%10);
			cout<<a<<endl;
		}
		if(a%10==0){
			cout<<a<<endl;
		}
	}
	return 0;
}


