#include <iostream>
using namespace std;



int n, cnt;
string s;
bool isName(const string& s) { // O(m)
	if (!('A' <= s[0] && s[0] <= 'Z')) return false; // 不是大写(可能是小写/数字)开头
	for (size_t i = 1; i < s.size(); i++) {
		// 是小写字母或数字或是结尾的标点
		if (!(('a' <= s[i] && s[i] <= 'z') || (i == s.size() - 1 && (s[i] == '.' || s[i] == '!' || s[i] == '?')))) return false;
	}
	return true;
}
int main() {
	cin >> n;
	while (n--) { // n次询问: O(n)
		cnt = 0;
		while (cin >> s) { // 输入
			if (isName(s)) {
				cnt++; // 添加名字记数
//				cout << s << ' ';
			}
			char endch = s[s.size() - 1]; // 最后一个字符
			if (endch == '.' || endch == '!' || endch == '?') break; // 句子结束
		}
//		cout << endl;
		cout << cnt << endl;
	}
	return 0;
}
/*
4
Lorem ipsum dolor sit Amet consectetur ad1p1scing elit Sed Do eiusmod Tempor incididunt ut labore et dolore magna Aliqua. 
Ut enim ad minim Veniam Quis nostrud Exercitation ullamco Laboris nisi ut aliquip ex Ea Comm0d0 consequat?
Duis aute irure Dolor in Reprehenderit In voluptate velit Esse cillum dolore Eu fugiat nulla Pariatur!
Excepteur sint occaecat cupidatat non pro1dent sunt 1n culpa qui Officia D3s3runt mollit Anim id est l4borum?
*/
