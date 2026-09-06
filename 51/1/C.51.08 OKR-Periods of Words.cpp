#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;


int n;
int j = 0;
int64_t cnt = 0;
char a[1000010];
int fail[1000010];
int main() {
	cin >> n >> a;
	fail[0] = fail[1] = 0;
	for (int i = 1; i < n; i++) { //求解next
		while (j && (a[i] != a[j])) {
			j = fail[j];
		}
		j += (a[i] == a[j]);
		fail[i + 1] = j;
	}
	for (int i = 1; i <= n; i++) {
		j = i;
		while (fail[j]) {
			j = fail[j];
		}
		if (fail[i] != 0) {
			fail[i] = j;
		}
		cnt += i - j;
	}
	cout << cnt << endl;
}

