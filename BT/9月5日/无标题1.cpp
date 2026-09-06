#include<iostream>
#include<stack>
#include<string>
using namespace std;
stack<int>q;
string c;
int main(){
	cin>>c;
	int i,j;
	int a=0;
	int len=c.size();
	for(int s=0;s<len;s++){
		if(c[s]=='@'){
			break;
		}else if(c[s]=='.'){
			q.push(a);
			a=0;
		}else if(c[s]<='9'&&c[s]>='0'){
			a=a*10+c[s]+'0';
		}else{
			if(c[s]=='+')i=q.top(),q.pop(),j=q.top(),q.pop(),q.push(j+i);
			if(c[s]=='-')i=q.top(),q.pop(),j=q.top(),q.pop(),q.push(j-i);
			if(c[s]=='*')i=q.top(),q.pop(),j=q.top(),q.pop(),q.push(j*i);
			if(c[s]=='/')i=q.top(),q.pop(),j=q.top(),q.pop(),q.push(j/i);
		}
	}
	cout<<q.top()<<endl;
	return 0;
}
