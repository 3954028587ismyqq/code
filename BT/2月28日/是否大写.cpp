#include <bits/stdc++.h>
using namespace std;


string s; 
int main(){
	cin>>s;
	if(s[0]>'Z'){
		cout<<"No"<<endl;
		return 0;
	}
	for(int i=1;i<s.size();i++){
		if(s[i]<'a'){
			cout<<"No"<<endl;
			return 0;
		}
	}
	cout<<"Yes"<<endl;
	return 0;
} 

