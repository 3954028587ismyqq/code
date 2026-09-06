#include "ReadScree.hpp"
#include "WriteBMP.hpp"
#include <unordered_map>
#include <numeric>
#include <tuple>
#include <queue>
#include <set>
using namespace std;

const int width = 1366;
const int height = 768;

vector<uint8_t> pixelData;
vector<PixelData> screenPixels;
unordered_map<uint64_t, size_t> mp;
array<array<PixelData, 1366>, 768> data;
priority_queue<pair<size_t, tuple<int, int, int>>> s;
int main() {
	screenPixels = CaptureScreenPixels();
	for (int i = 0; i < width * height; i++) {
		mp[screenPixels[i].r << 16 | screenPixels[i].g << 8 | screenPixels[i].b]++;
	}
	for (auto[color, cnt] : mp) {
		int r, g, b;
		r = (color >> 16) & 0xFF;
		g = (color >> 8) & 0xFF;
		b = color & 0xFF;
		s.push({cnt, {r, g, b}});
	}
	int i = 100;
	while (i--) {
		auto[cnt, color] = s.top();
		s.pop();
		auto[r, g, b] = color;
		printf("(%d, %d, %d): %d\n", r, g, b, cnt);
	}
	
	return 0;
}
