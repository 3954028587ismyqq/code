#include <bits/stdc++.h>
using namespace std;

long long n; 
long long ans = 0; 

priority_queue<long long, vector<long long>> q; 


struct st {
	int d; 
	long long p; 
};
st a[300005]; 


bool cmp(st x, st y) {
	return x.d < y.d;
}

int main() {
	
	cin >> n;
	
	for (long long i = 1; i <= n; i++) {
		cin >> a[i].d >> a[i].p;
	}
	
	sort(a + 1, a + n + 1, cmp);
	long long t = n; 
	
	for (long long i = n; i >= 1; i--) {
		
		while (i == a[t].d && t >= 1) {
			q.push(a[t].p); 
			t--;
		}
		
		if (!q.empty()) {
			
			ans += q.top();
			q.pop(); 
		}
	}
	
	cout << ans << endl;
	return 0;
}

