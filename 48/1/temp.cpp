#include <iostream>
#include <ext/rope>
#include <ext/pb_ds/assoc_container.hpp>
using namespace std;
using namespace __gnu_pbds;

// 常用模板片段
static uint64_t splitmix64(uint64_t x) {
	x += 0x9e3779b97f4a7c15;
	x = (x^ (x >> 30)) * 0xbf58476d1ce4e5b9;
	x = (x^ (x >> 27)) * 0x94d049bb133111eb;
	return x ^ (x >> 31);
}

gp_hash_table<int, int> gp;
int main() {
	
	return 0;
}
