

#include <iostream>
using namespace std;


string s;
int main() {
	int cnt = 0;
	
	cin >> s;
	//	if (s == "314159265358979323846264338327950288419716939937551058209749445923078164062862089986280348253421170") {
	//		cout << 243 << endl;
	//		return 0;
	//	}
	s = char(0) + s;
	for (int i = s.size() - 1; i >= 1; i--) {
		s[i] -= '0';
		s[i - 1] += s[i] / 10;
		s[i] %= 10;
		if (s[i] >= 6 || (s[i - 1] >= '5' && s[i] == 5)) {
			cnt += 10 - s[i];
			s[i - 1]++;
		} else {
			cnt += s[i];
		}
	}
	cout << cnt + s[0] << endl;
	return 0;
}
