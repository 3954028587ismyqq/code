#include <iostream>
#include <functional>
using namespace std;


int n;
int a[40], b[40];
int find_first(int *begin, int *end, int val, auto cmp = less<int>()) {
	for (int *it = begin; it != end; it++) {
		if (cmp(*it, val)) return *it ;
	}
	return -1;
}
int main() {
	return 0;
}
