#include <algorithm>
#include <windows.h>
#include <utility>


struct Color {
	int R, G, B;
	constexpr Color() {}
	constexpr Color(int r, int g, int b): R(r), G(g), B(b){}
	constexpr Color(unsigned int rgb): R(GetRValue(rgb)), G(GetGValue(rgb)), B(GetBValue(rgb)){}
	constexpr operator unsigned int() const {
		return RGB(R, G, B);
	}
	constexpr unsigned int GetValue() const{
		return *this;
	}
	// 基础赋值
	Color& operator=(const Color& other) {
		if (this != &other) {
			R = other.R;
			G = other.G;
			B = other.B;
		}
		return *this;
	}
	// COLORREF赋值
	Color& operator=(COLORREF rgb) {
		R = GetRValue(rgb);
		G = GetGValue(rgb);
		B = GetBValue(rgb);
		return *this;
	}
	// 移动赋值
	Color& operator=(Color&& other) noexcept {
		R = std::exchange(other.R, 0);
		G = std::exchange(other.G, 0);
		B = std::exchange(other.B, 0);
		return *this;
	}
	// 加法
	Color operator+(const Color& rhs) const {
		return {
			std::clamp(R + rhs.R, 0, 255),
			std::clamp(G + rhs.G, 0, 255),
			std::clamp(B + rhs.B, 0, 255)
		};
	}
	// 减法
	Color operator-(const Color& rhs) const {
		return {
			std::clamp(R - rhs.R, 0, 255),
			std::clamp(G - rhs.G, 0, 255),
			std::clamp(B - rhs.B, 0, 255)
		};
	}
	// 复合运算
	Color& operator+=(const Color& rhs) {
		*this = *this + rhs;
		return *this;
	}
	Color& operator-=(const Color& rhs) {
		*this = *this - rhs;
		return *this;
	}
};


// 自定义数字概念
template<typename T>
concept number = std::integral<T> || std::floating_point<T>;
