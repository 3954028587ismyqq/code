#include <iostream>
#include <cstring>
using namespace std;


int t, k;
int main() {
	scanf("%d", &t);
	while(t--) {
		scanf("%d", &k);
		if (k == 0) {
			printf("1\n");
			continue;
		}
		printf("%s\n", ((k & 1 ? "4" : "") + string(k >> 1, '8')).c_str());
	}
	return 0;
}
