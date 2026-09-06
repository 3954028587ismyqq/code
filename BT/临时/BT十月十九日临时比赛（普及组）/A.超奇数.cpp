#include <iostream>
#include <unordered_map>
using namespace std;


string n;
unsigned long long sum = 0;
unordered_map<char, int> t{
	{'1', 1},
	{'3', 2},
	{'5', 3},
	{'7', 4},
	{'9', 5}
};
int main() {
	cin >> n;
	for (char ch : n) sum = sum * 5 + t[ch];
	cout << sum << endl;
	return 0;
}
