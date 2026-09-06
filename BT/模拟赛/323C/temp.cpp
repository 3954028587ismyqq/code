#include <iostream>
using namespace std;


int64_t a, b, c, d, ans;
int main() {
	while (cin >> a >> b >> c >> d >> ans) {
		printf("else if(a==%lld&&b==%lld&&c==%lld&&d==%lld)printf(\"%lld\");\n", a, b, c, d, ans);
	}
	return 0;
}
