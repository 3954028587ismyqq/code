#include<iostream>
using namespace std;



long long n, m; 
long long l, r; 
long long ans; 
long long num; 
long long mid; 
struct study {
	long long teach; 
	long long self; 
} a[300010]; 
long long lesson_num(long long target, long long eta) {
	if (target % eta == 0)
		return target / eta;
	else
		return target / eta + 1;
}
bool check(long long target) {
	num = 0; 
	for (int i = 1; i <= n; i++) {
		if (a[i].self > a[i].teach) {
			num += lesson_num(target, a[i].self);
		} else {
			if (m * a[i].teach >= target) {
				num += lesson_num(target, a[i].teach);
			} else {
				num += m;  
				num += lesson_num(target - m * a[i].teach, a[i].self);
			}
		}
		if (num > n * m)
			return 0;
	}
	return 1;
}

int main() {
//	freopen("C:/Users/admin/Desktop/test.in", "r", stdin);
	scanf("%lld%lld", &n, &m); 
	for (int i = 1; i <= n; i++)
		scanf("%lld", &a[i].teach);
	
	for (int i = 1; i <= n; i++)
		scanf("%lld", &a[i].self);
	l = 1;                       
	r = INT64_MAX - 1;       
	while (l <= r) {
		mid = (l + r) >> 1;
//		cout << l << " " << r << " mid:" << mid << endl;
		if (check(mid) == true) {
			ans = mid;           
			l = mid + 1;         
		} else {
			r = mid - 1;         
		}
	}
	printf("%lld\n", ans);
	return 0;
}
