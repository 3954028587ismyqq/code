#include <algorithm>
#include <iostream>
using namespace std;


int n, m;
int a[1000005];
bool check(int x) {
	int last = -1;
	
	for (int i = 1; i <= m; i++) {
		int now = a[i];
		
		if (now >= last + 2) {
			int temp = now - last - 1;
			
			if (temp > x) {
				return false;
			}
			
			int max1, max2;
			max1 = now + x - temp * 2;
			max2 = now + (x - temp) / 2;
			
			last = max(max1, max2);
		} else if (now <= last + 1) {
			last = max(last, now + x);
		}
	}
	return last >= n;
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		cin >> a[i];
	}
	sort(a + 1, a + m + 1);
	int l = 0, r = n * 2, ans;
	while(l <= r) {
		int mid = (l + r) / 2;
		if (check(mid)) {
			ans = mid;
			r = mid - 1;
		} else {
			l = mid + 1;
		}
	}
	cout << ans << endl;
	return 0;
}
