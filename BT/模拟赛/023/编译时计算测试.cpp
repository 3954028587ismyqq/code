#include <array>
#include <iostream>
constexpr int N = 100000;


constexpr std::array<int, N> make_factorial_table() {
	std::array<int, N> table{};
	table[0] = 1;
	for (int i = 1; i < N; ++i) {
		table[i] = table[i - 1] * i % 100;
	}
	return table;
}
constexpr auto factorial_table = make_factorial_table();
//static_assert(factorial_table[5] == 120, "编译期计算错误");
int main() {
	freopen("temp", "w", stdout);
	for (int i = 0; i < N; ++i) {
		std::cout << i << "! = " << factorial_table[i] << '\n';
	}
}
