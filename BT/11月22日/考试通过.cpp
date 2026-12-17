#include <bits/stdc++.h>
using namespace std;


int main(){
	int n,m;
	cin >> n >> m;
	int t,cnt=0;
	while(n--){
		cin >> t;
		if(t >= m)cnt++;
	}
	cout << cnt <<endl;
	return 0;
}
