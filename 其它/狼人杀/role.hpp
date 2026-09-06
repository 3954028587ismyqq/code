#include <iostream>
#include <string>
#include <vector>
#include <random>

class Role;
class Werewolf;
class Civilian;
class Hunter;
class Witch;
class Guard;
class Dreamcatcher;
class Prophet;
int random_int(int l, int r) {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dis(l, r);
	return dis(gen);
}
namespace game {
	int last_confused;
	int confused;
	std::vector<Role> game_players;
	std::vector<Werewolf> werewolfs;
	std::vector<int> vote;
}
// 基础类
class Role {
	public:
		int maximum_number; // 最大数量
		std::string name; // 名字
		std::string introduction; // 介绍
		bool is_alive = true;
		std::string cause_death = ""; //死因
		int id;
};

// 狼人类
class Werewolf : public Role {
	public:
		Werewolf(int a) {
			maximum_number = 0x3fffffff;
			name = "狼人";
			introduction = R"()";
			this->id = a;
		}
};

// 平民类
class Civilian : public Role {
	public:
		Civilian(int a) {
			maximum_number = 0x3fffffff;
			name = "平民";
			introduction = R"()";
			this->id = a;
		}
};

// 猎人
class Hunter : public Role {
	public:
		Hunter(int a) {
			maximum_number = 0x3fffffff;
			name = "猎人";
			introduction = R"()";
			this->id = a;
		}
};

// 女巫
class Witch : public Role {
	public:
		Witch(int a) {
			maximum_number = 1;
			name = "女巫";
			introduction = R"()";
			this->id = a;
		}
};

// 守卫
class Guard : public Role {
	public:
		Guard(int a) {
			maximum_number = 1;
			name = "守卫";
			introduction = R"()";
			this->id = a;
		}
};

// 摄梦者
class Dreamcatcher : public Role {
	public:
		Dreamcatcher(int a) {
			maximum_number = 1;
			name = "摄梦者";
			introduction = R"()";
			this->id = a;
		}
		void hypnosis(int id_) {
			game::last_confused = game::confused;
			game::confused = id_;
			if (game::last_confused == game::confused) {
				game::game_players[id].is_alive = false;
			}
		}
};

// 预言家
class Prophet : public Role {
	public:
		Prophet(int a) {
			maximum_number = 1;
			name = "预言家";
			introduction = R"()";
			this->id = a;
		}
};

// 狼王
class WolfKing : public Role {
	public:
		WolfKing(int a) {
			maximum_number = 2;
			name = "狼王";
			introduction = R"()";
			this->id = a;
		}
};

// 血月使徒(机械)
class
