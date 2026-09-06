
#include <cstdio>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <string>
#include <windows.h>

static int speed = 800;

enum class MusicNote : int {
	// 低音区
	QDo = 262,
	QRe = 294,
	QMi = 330,
	QFa = 349,
	QSo = 392,
	QLa = 440,
	QSi = 494,
	
	// 中音区
	Do = 523,
	Re = 578,
	Mi = 659,
	Fa = 698,
	So = 784,
	La = 880,
	Si = 988,
	
	// 高音区
	Do1 = 1046,
	Re1 = 1175,
	Mi1 = 1318,
	Fa1 = 1400,
	So1 = 1568,
	La1 = 1760,
	Si1 = 1976,
	
	// 半音阶低音区
	SqDo = 277,
	SqRe = 311,
	SqFa = 370,
	SqSo = 415,
	SqLa = 466,
	
	// 半音阶中音区
	SDo = 554,
	SRe = 622,
	SFa = 740,
	SSo = 831,
	SLa = 932,
	
	// 半音阶高音区
	SDo1 = 1109,
	SRe1 = 1245,
	SFa1 = 1480,
	SSo1 = 1661,
	SLa1 = 1865
};

void play(MusicNote note, int duration) {
	Beep(static_cast<int>(note), duration);
}

const std::unordered_map<std::string, MusicNote> MusicNote_map = {
	{"QDo", MusicNote::QDo}, {"QRe", MusicNote::QRe}, {"QMi", MusicNote::QMi},
	{"QFa", MusicNote::QFa}, {"QSo", MusicNote::QSo}, {"QLa", MusicNote::QLa}, {"QSi", MusicNote::QSi},
	{"Do", MusicNote::Do}, {"Re", MusicNote::Re}, {"Mi", MusicNote::Mi},
	{"Fa", MusicNote::Fa}, {"So", MusicNote::So}, {"La", MusicNote::La}, {"Si", MusicNote::Si},
	{"Do1", MusicNote::Do1}, {"Re1", MusicNote::Re1}, {"Mi1", MusicNote::Mi1},
	{"Fa1", MusicNote::Fa1}, {"So1", MusicNote::So1}, {"La1", MusicNote::La1}, {"Si1", MusicNote::Si1},
	{"SqDo", MusicNote::SqDo}, {"SqRe", MusicNote::SqRe}, {"SqFa", MusicNote::SqFa},
	{"SqSo", MusicNote::SqSo}, {"SqLa", MusicNote::SqLa},
	{"SDo", MusicNote::SDo}, {"SRe", MusicNote::SRe}, {"SFa", MusicNote::SFa},
	{"SSo", MusicNote::SSo}, {"SLa", MusicNote::SLa},
	{"SDo1", MusicNote::SDo1}, {"SRe1", MusicNote::SRe1}, {"SFa1", MusicNote::SFa1},
	{"SSo1", MusicNote::SSo1}, {"SLa1", MusicNote::SLa1}
};

void play(std::istream& stream) {
	int b = 1;
	std::string line;
	while (std::getline(stream, line)) {
		// 跳过空行和注释
		if (line.empty() || line[0] == '#') {
			continue;
		}
		
		std::istringstream iss(line);
		std::string MusicNote_str;
		int duration = -1;
		
		iss >> MusicNote_str;
		if (MusicNote_str.empty()) {
			continue;
		}
		
		if (MusicNote_str == "set") {
			if (!(iss >> duration)) {
				std::cerr << "Invalid set command: " << line << std::endl;
				continue;
			}
			b = duration;
			continue;
		} else if (MusicNote_str == "0") {
			if (!(iss >> duration)) {
				std::cerr << "Invalid sleep duration: " << line << std::endl;
				continue;
			}
			Sleep(duration);
			continue;
		}
		
		// 读取可选的持续时间
		iss >> duration;
		int final_duration = (duration == -1) ? speed * b : duration * b;
		
		auto it = MusicNote_map.find(MusicNote_str);
		if (it == MusicNote_map.end()) {
			std::cerr << "Unknown MusicNote: " << MusicNote_str << std::endl;
			continue;
		}
		
		if (final_duration <= 0) {
			std::cerr << "Invalid duration: " << final_duration << std::endl;
			continue;
		}
		
		play(it->second, final_duration);
	}
}

int main() {
	std::cout << "音乐播放器已启动！" << std::endl;
	std::cout << "请输入乐谱指令（输入'exit'退出）：" << std::endl;
	
	std::string input;
	while (true) {
		std::cout << "> ";
		std::getline(std::cin, input);
		
		if (input == "exit") {
			break;
		}
		
		if (input == "demo") {
			// 演示小星星
			std::string demo_score = 
			"Do 500\nRe 500\nMi 500\nDo 500\n"
			"Mi 500\nFa 500\nSo 1000\n"
			"So 500\nLa 500\nSo 500\nFa 500\n"
			"Mi 500\nDo 500\nRe 500\nDo 1000";
			
			std::istringstream demo_stream(demo_score);
			play(demo_stream);
		} else if (!input.empty()) {
			std::istringstream input_stream(input);
			play(input_stream);
		}
	}
	
	std::cout << "音乐播放器已关闭。" << std::endl;
	return 0;
}

