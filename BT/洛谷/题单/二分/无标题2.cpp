#include<iostream>
#include<string> 
using namespace std;

int main() {
	int b;
	cin >> b;
	for (int i = 1; i <= b; i++) {
		string s;
		cin >> s;
		if (s.empty()) {
			cout << endl;  // 空字符串也换行
			continue;
		}
		// 首字母大写
		if (s[0] >= 'a' && s[0] <= 'z') {
			s[0] -= 32;
		}
		// 其余字母小写
		for (int j = 1; j < s.size(); j++) {
			if (s[j] >= 'A' && s[j] <= 'Z') {
				s[j] += 32;
			}
		}
		cout << s << endl;  // 每个字符串输出后换行
	}
	return 0;
}
