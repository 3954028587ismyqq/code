#include<bits/stdc++.h>
using namespace std;
const int N=4e5+10;
priority_queue<int,vector<int>,greater<int>> pqg;
int n,k,a[N],x=0x3f3f3f3f;
int main(){
	scanf("%d%d",&n,&k);
	for(int i=l;i<=n;i++)scanf("%d",&a[i]);for(int i=k;i>=1;i--)if(pq.size()==0||a[i]<a[pq.top()]) pq. push(i);for(int i=k+l;i<=n;i++)
		while(pq. size()>=1&&a[pq.top()]<a[i])//判断是否a[pq.top()]<a[i]，优先队列，前面小的不行，
			x=min(x,i-pq.top());pq. pop();
	if(x==0x3f3f3f3f)cout<<"-1\n";
	else cout<<x<<endl;
	return 0;
}
