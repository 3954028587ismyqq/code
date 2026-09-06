#include<iostream>
#include<queue>
using namespace std;
queue<int>q;
int main(){
	int n,m;
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		q.push(i);
	}
	int s=1;
	while(q.size()>1){
		if(s==m){
			q.pop();
			s=1;
		}else{
			q.push(q.front());
			q.pop();
			s++;
		}
	}
	cout<<q.front();
	return 0;
}
