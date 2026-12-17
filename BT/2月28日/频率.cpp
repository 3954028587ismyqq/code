#include <bits/stdc++.h>
using namespace std;


map<char,int> m;
string s;
int maxn;
char c;
int main(){
	cin>>s;
	for(auto&& ch:s){
		int t = count(s.begin(),s.end(),ch);
		if(t > maxn){
			c=ch;
			maxn=t;
		}
	}
	cout<<c<<endl;
	return 0;
}

