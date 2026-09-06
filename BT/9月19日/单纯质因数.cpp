#include <unordered_map>
#include <iostream>
using namespace std;


int n;
int pram[9594], top = 0;
unordered_map<int, bool> mp;
void init() {
	for (int i = 2; i <= 100010; i++) {
		pram[++top] = i * i;
		for (int j = 2; j <= i / j; j++) {
			if (i % j == 0) {
				mp[i] = 1;
				top--;
				break;
			}
		}
	}
}
int main() {
	init();
	cin >> n;
	for (int i = 4; i <= n; i++) {
		if (!mp[i]) continue;
		bool f = true;
		for (int j = 1; pram[j] <= i; j++) {
//			cout << pram[j] << " ";
			if (i % pram[j] == 0) {
				f = false;
				break;
			}
		}
//		cout << endl;
		if (f) cout << i << " ";
	}
	return 0;
}
