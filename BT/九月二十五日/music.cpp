#include <windows.h>
#include <vector>
#include <thread>
#include <iostream>

// 单个音符：频率(Hz) + 持续时间(毫秒)
struct Note {
	DWORD freq;
	DWORD duration;
};

using SFX = std::vector<Note>;

// 音效定义（与你的参数完全一致）
const SFX SFX_MOVE     = {{300, 15}};
const SFX SFX_ROTATE   = {{523, 25}};
const SFX SFX_DROP     = {{220, 40}};
const SFX SFX_CLEAR_1  = {{784, 60}, {1047, 80}};
const SFX SFX_CLEAR_2  = {{659, 60}, {784, 60}, {1047, 100}};
const SFX SFX_CLEAR_3  = {{523, 60}, {659, 60}, {784, 60}, {1047, 120}};
const SFX SFX_CLEAR_4  = {{523, 50}, {659, 50}, {784, 50}, {1047, 50}, {1319, 150}};
const SFX SFX_OVER     = {{523, 180}, {392, 180}, {330, 180}, {262, 400}};

// 同步播放：会阻塞当前线程直到播放完毕
void PlaySFX(const SFX& sfx) {
	for (const Note& note : sfx) {
		Beep(note.freq, note.duration);
		Sleep(200);
	}
}

// 异步播放：不阻塞，适合游戏主循环
void PlaySFXAsync(const SFX& sfx) {
	std::thread([sfx]() {
		for (const Note& note : sfx) {
			Beep(note.freq, note.duration);
		}
		}).detach();
}

int main() {
	// 依次试听所有音效
	PlaySFX(SFX_MOVE);      Sleep(2000);
	PlaySFX(SFX_ROTATE);    Sleep(2000);
	PlaySFX(SFX_DROP);      Sleep(2000);
	PlaySFX(SFX_CLEAR_1);   Sleep(2000);
	PlaySFX(SFX_CLEAR_2);   Sleep(2000);
	PlaySFX(SFX_CLEAR_3);   Sleep(2000);
	PlaySFX(SFX_CLEAR_4);   Sleep(2000);
	PlaySFX(SFX_OVER);
	
	return 0;
}
