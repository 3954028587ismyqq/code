#include<bits/stdc++.h>
using namespace std;
struct Spirit{
	int id;
	int age;
};
Spirit spirit[2005];
bool cmp(Spirit a1,Spirit a2){
	if(a1.age!=a2.age){
		return a1.age>a2.age;
	}
	else{
		return a1.id<a2.id;
	}
}
int main(){
	int n;
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>spirit[i].age;
		spirit[i].id=i;
	}
	sort(spirit+1,spirit+n+1,cmp);
	for(int i=1;i<=n;i++){
		cout<<spirit[i].age<<" "<<spirit[i].id<<" ";
	}
	return 0;
}
