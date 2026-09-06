
#pragma once
#include "gomoku_board.hpp"
#include "evaluator.hpp"
#include <optional>
#include <unordered_map>
#include <vector>
#include <future>



struct pair_hash {
	template <class T1, class T2>     std::size_t operator() (const std::pair<T1, T2>& p) const {
		auto h1 = std::hash<T1> {}(p.first);
		auto h2 = std::hash<T2> {}(p.second);
		return h1 ^ h2;
	}
};
class GomokuAI {
	public:
		using Move = std::pair<int, int>;

		GomokuAI(const GomokuBoard& board, const PatternEvaluator& evaluator);
		Move find_best_move();

	private:
		struct TTEntry {
			int depth;
			int score;
			Move move;
			char node_type; // 'E'xact, 'L'ower, 'U'pper
		};

		const GomokuBoard& board_;
		const PatternEvaluator& evaluator_;
		std::unordered_map<GomokuBoard::ZobristKey, TTEntry> transposition_table_;
		std::unordered_map<int, std::vector<Move>> killer_moves_;
		std::unordered_map<Move, int, pair_hash> history_table_;

		std::pair<Move, int> alpha_beta(int depth, int alpha, int beta, bool maximizing);
		std::vector<Move> generate_moves() const;
		bool is_terminal() const;

		struct pair_hash {
			size_t operator()(const Move& p) const {
				return std::hash<int> {}(p.first) ^ std::hash<int> {}(p.second);
			}
		};
};

