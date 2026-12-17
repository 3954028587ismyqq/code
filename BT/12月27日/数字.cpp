#include <bits/stdc++.h> 
using namespace std;


int n,t;
int main(){
	cin >> n;
	while(n--){
		cin >> t;
		if((t+1)%3==0 || (t-1)%3==0){
			cout<<"First"<<endl;
		}else{
			cout<<"Second"<<endl;
		}
	}
	return 0;
}
