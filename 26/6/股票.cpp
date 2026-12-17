#include <iostream>
using namespace std;


int n;
double a[1000005], dp[1000005];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	dp[1] = 1;
	for (int i = 2; i <= n; i++) {
//		printf("i = %d\n", i);
//		printf("\tdp[i - 1] = %lf\n\ta[i - 1] = %lf\n\ta[i] = %lf\n\n", dp[i - 1], a[i - 1], a[i]);
		double t1, t2, t3;
		t1 = dp[i - 1] / a[i - 1];
		t2 = t1 * a[i];
		t3 = max(t2, dp[i - 1]);
//		printf("\t%lf / %lf = %lf\n\t%lf *  %lf = %lf\n\tmax(%lf, %lf) = %lf\n\n\n", 
//			dp[i - 1], a[i - 1], t1, t1, a[i], t2, t2, dp[i - 1], t3);
		dp[i] = t3;
//		printf("##########################dp[i] = %lf\n", dp[i]);
//		cout << "##########################dp[i] = " << dp[i] << endl;
	}
	printf("%.0lf\n", dp[n]);
	return 0;
}
/*
5
10 6 15 4 12 

2
2.00
3.00

*/
