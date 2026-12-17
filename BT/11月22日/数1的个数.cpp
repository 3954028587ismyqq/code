#include <bits/stdc++.h>
using namespace std;


long long n,a[300005],b[300005],maxn,minn,ansmax,ansmin;
int main() {
	cin >> n;
	for(int i=1;i<=n;i++){
		cin >> a[i];
		b[i]=b[i-1]+(a[i] == 0 ? 1 : -1);
	}
	for(int i=1;i<=n;i++){
		ansmax=max(ansmax,b[i]-minn);
		ansmin=min(ansmin,b[i]-maxn);
		maxn=max(maxn,b[i]);
		minn=min(minn,b[i]);
	}
	cout << ansmax-ansmin+1;
    return 0;
}
