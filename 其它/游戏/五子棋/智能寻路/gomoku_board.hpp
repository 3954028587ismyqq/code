
#pragma once
#include <array>
#include <vector>
#include <cstdint>
#include <random>


enum class Player { EMPTY, BLACK, WHITE };
class GomokuBoard {
	public:
		static constexpr int SIZE = 11;
		using ZobristKey = uint64_t;
	private:
		std::array<std::array<Player, SIZE>, SIZE> board_;
		Player current_player_;
		std::vector<std::pair<int, int>> move_history_;
		std::array<std::array<std::array<ZobristKey, 3>, SIZE>, SIZE> zobrist_table_;
		ZobristKey hash_;

	public:
		GomokuBoard();
		bool make_move(int x, int y);
		bool undo_move();
		bool check_win(int x, int y) const;
		ZobristKey hash() const {
			return hash_;
		}
		Player at(int x, int y) const {
			return this->board_[x][y];
		}
		Player current_player() const {
			return current_player_;
		}
		std::vector<std::pair<int, int>> move_history() const {
			return move_history_;
		}
};
GomokuBoard::GomokuBoard() {
	std::mt19937_64 gen(42);
	std::uniform_int_distribution<ZobristKey> dist;
	for (auto& row : zobrist_table_)
		for (auto& cell : row)
			for (auto& val : cell)
				val = dist(gen);
	hash_ = 0;
}

bool GomokuBoard::make_move(int x, int y) {
	if (board_[x][y] != Player::EMPTY) return false;

	board_[x][y] = current_player_;
	hash_ ^= zobrist_table_[x][y][static_cast<int>(current_player_)];
	move_history_.emplace_back(x, y);
	current_player_ = (current_player_ == Player::BLACK) ? Player::WHITE : Player::BLACK;
	return true;
}

bool GomokuBoard::check_win(int x, int y) const {
	constexpr std::array<std::pair<int, int>, 4> directions = {{{1, 0}, {0, 1}, {1, 1}, {1, -1}}};
	const Player player = board_[x][y];

	for (const auto& [dx, dy] : directions) {
		int count = 1;
		for (int i = 1; i < 5; ++i) {
			int nx = x + i * dx, ny = y + i * dy;
			if (nx < 0 || nx >= SIZE || ny < 0 || ny >= SIZE || board_[nx][ny] != player) break;
			++count;
		}
		for (int i = 1; i < 5; ++i) {
			int nx = x - i * dx, ny = y - i * dy;
			if (nx < 0 || nx >= SIZE || ny < 0 || ny >= SIZE || board_[nx][ny] != player) break;
			++count;
		}
		if (count >= 5) return true;
	}
	return false;
}
