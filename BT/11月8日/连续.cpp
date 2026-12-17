#include <bits/stdc++.h>
using namespace std;


int main(){
	string s,c="";
	int n,q;
	cin >> n >> q;
	cin >> s;
	int b[n];
	for(int i=1;i<n;i++){
		b[i]=0;
		if(s[i] == s[i-1])b[i]=1;
	}
	for(int i=1;i<n;i++){
		b[i] += b[i-1];
	}
	while(q--){
		int l,r;
		cin >> l >> r;
		c += to_string(b[r-1] - b[l-1]) + "\n";
	}
	cout<<c;
	return 0;
}
