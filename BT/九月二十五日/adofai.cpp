#include <iostream>
using namespace std;


int n, f = 1, td, bpm = 180;
int d[] {-180, 0, 0, 90, 180, 270, 0, 0, 90, 999, 0};
int main() {
	n = sizeof(d) / sizeof(int) - 1;
	for (int i = 1; i <= n; i++) {
		if (d[i] == 999) continue;
		if (d[i - 1] == 999) td = d[i - 2];
		else td = d[i - 1] + 180;
		cout << ((td - d[i]) * f % 360 + 360) % 360 << " ";
	}
	return 0;
}
