
#include <windows.h>
#include <mmsystem.h>

int main() {
//	mciSendString("open \"C:/Users/admin/Desktop/145201.mp4\" alias myvideo", NULL, 0, NULL);
//	mciSendString("play myvideo", NULL, 0, NULL);

	mciSendString("open \"C:/Users/admin/Downloads/M800001OB89H0O0wO5.mp3\" alias mytrack", NULL, 0, NULL);
	mciSendString("play mytrack", NULL, 0, NULL);

	// 等待用户按键停止
	system("pause");

	// 停止并释放资源
	mciSendString("stop mytrack", NULL, 0, NULL);
	mciSendString("close mytrack", NULL, 0, NULL);

	return 0;
}

