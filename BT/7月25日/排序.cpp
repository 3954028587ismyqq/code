#include <iostream>
using namespace std;


int n, ans = 0, sum = 0;  
int a[1000005];  
int b[3][3], c[3];        
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		scanf("%d", &a[i]);
		c[a[i]]++;  
	}
	for (int i = 1; i <= c[0]; i++) {
		b[0][a[i]]++;  
	}
	for (int i = c[0] + 1; i <= c[0] + c[1]; i++) {
		b[1][a[i]]++;  
	}
	for (int i = c[0] + c[1] + 1; i <= n; i++) {
		b[2][a[i]]++;  
	}
	for (int i = 0; i <= 1; i++) {
		for (int j = i + 1; j <= 2; j++) {
			ans += min(b[i][j], b[j][i]);
			sum += abs(b[i][j] - b[j][i]);
		}
	}
	cout << ans + (sum / 3) * 2 << endl;
	return 0;
}

