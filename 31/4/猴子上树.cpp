#include <cstring>
#include <iostream>
#include <algorithm>
using namespace std;


long long n, m;
long long a[6000], b[6000];
long long f[6000];
int main() {
	cin >> n;
	for (long long i = 1; i <= n; i++) {
		cin >> a[i];
	}
	cin >> m;
	for (long long i = 1; i <= m; i++) {
		cin >> b[i];
	}
	sort(a + 1, a + n + 1);
	sort(b + 1, b + m + 1);
	memset(f, 127, sizeof(f));
	for (long long i = n; i >= 1; i--) {
		for (long long j = 1; j <= min(m, i); j++) {
			f[j] = min(f[j], f[j + 1] + abs(a[i] - b[j]));
		}
		f[m + 1] = 0x3fffffff;
	}
	cout << f[1] << endl;
	return 0;
}
/*
###>==0
9
16 5 7 14 9 13 17 18 10 
8
6 14 15 16 17 7 1 8 

###>==1
5	7	9	10	13	14	16	17	18
1	6	7	8	14	15	16	17


f[j] = min(f[j], f[j - 1] + abs(a[i] - b[j]));
###>==2
	#->==0
		4	inf	inf	inf	inf	inf	inf	inf
	#->==2
		4	5	inf	inf	inf	inf	inf	inf
	#->==3
		4	5	7	inf	inf	inf	inf	inf
	#->==4
		4	5	7	9	inf	inf	inf	inf
	#->==5
		4	5	7	9	10	inf	inf	inf
	#->==6
		4	5	7	9	10	11	inf	inf
	#->==7
		4	5	7	9	10	11	11	inf
	#->==8
		4	5	7	9	10	11	11	11
	#->==9
		4	5	7	9	10	11	11	11
*/
