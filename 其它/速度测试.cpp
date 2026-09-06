
#include <iostream>
#include <random>
#include <ctime>
using namespace std;

long long t, x, y;
int main() {
	double sum = 0;
	for (int i = 1; i <= 20; i++) {
//		srand(clock());
//		x = rand();
//		srand(clock());
//		y = rand();
		random_device d;
		clock_t startTime = clock();
		for (long long j = 1; j <= 1000000; j++) {
			x = d();
		}
		clock_t endTime = clock();
		int duration = endTime - startTime; // 净运行时间
		sum += duration;
		printf("Test%d: %dms\n", i, duration);
	}
	printf("Average: %.1fms\n", sum / 20.0);
	return 0;
}
/*
数量：100000000
op		优化前		优化后
;		211.2		0.0
+		16.6		0.0
-		16.5		0.0
*		66.1		0.0
/		278.8		0.0
%		257.7		0.0
<>		77.2		0.0
<<		55.1		0.0
rand	1498.4		1438.2
srand	3123.6		2892.7

数量：1000000
device	359.8	380.2
mt19937 4.3		4.2


*/
