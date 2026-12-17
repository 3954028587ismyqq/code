#include <bits/stdc++.h>
using namespace std;
int main(){
	string s,c="";
	cin >> s;
	int n=s.size(),top =0;
	for(int i=0;i<n; i++){
//		cout<< endl;
//		cout << "i=" << i <<" ";
		c += s[i];
//		cout << "C="<< c << " ";
		top=c.size()-1;
//		cout << "top="<< top<<" ";
		if(top+1 >=3){
			if(c[top-2]=='A'&&c[top-1]=='B'&& c[top]== 'C'){
				c=c.substr(0,top-2);
//				cout << "c2=" << c;
			}
		}
	}
	cout<<c<<endl;
	return 0;
}
