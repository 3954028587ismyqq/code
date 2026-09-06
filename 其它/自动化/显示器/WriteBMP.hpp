#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>

#pragma pack(push, 1)
struct bitmapfileheader {
	uint16_t bfType;
	uint32_t bfSize;
	uint16_t bfReserved1;
	uint16_t bfReserved2;
	uint32_t bfOffBits;
};
struct bitmapinfoheader {
	uint32_t biSize;
	int32_t biWidth;
	int32_t biHeight;
	uint16_t biPlanes;
	uint16_t biBitCount;
	uint32_t biCompression;
	uint32_t biSizeImage;
	int32_t biXPelsPerMeter;
	int32_t biYPelsPerMeter;
	uint32_t biClrUsed;
	uint32_t biClrImportant;
};
#pragma pack(pop)

void writeBMP(const std::string& filename, int width, int height, std::vector<uint8_t>& pixelData) {
	bitmapfileheader fileHeader;
	bitmapinfoheader infoHeader;

	// 初始化文件头
	fileHeader.bfType = 0x4D42; // 'BM'
	fileHeader.bfSize = sizeof(bitmapfileheader) + sizeof(bitmapinfoheader) + pixelData.size();
	fileHeader.bfReserved1 = 0;
	fileHeader.bfReserved2 = 0;
	fileHeader.bfOffBits = sizeof(bitmapfileheader) + sizeof(bitmapinfoheader);

	// 初始化信息头
	infoHeader.biSize = sizeof(bitmapinfoheader);
	infoHeader.biWidth = width;
	infoHeader.biHeight = height;
	infoHeader.biPlanes = 1;
	infoHeader.biBitCount = 24;
	infoHeader.biCompression = 0;
	infoHeader.biSizeImage = 0;
	infoHeader.biXPelsPerMeter = 0;
	infoHeader.biYPelsPerMeter = 0;
	infoHeader.biClrUsed = 0;
	infoHeader.biClrImportant = 0;

	std::ofstream file(filename, std::ios::binary);
	if (!file.is_open()) {
		std::cerr << "无法打开文件 " << filename << std::endl;
		return;
	}

	file.write(reinterpret_cast<char*>(&fileHeader), sizeof(fileHeader));
	file.write(reinterpret_cast<char*>(&infoHeader), sizeof(infoHeader));
	file.write(reinterpret_cast<char*>(pixelData.data()), pixelData.size());
	file.close();
}


