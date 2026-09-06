
#pragma once
#include "gomoku_board.hpp"

class PatternEvaluator {
public:
	int evaluate(const GomokuBoard& board) const;
	
private:
	enum Pattern { FIVE, STRAIGHT_FOUR, FOUR, THREE, TWO, ONE };
	static constexpr std::array<int, 6> pattern_values = {
		100000, 10000, 1000, 100, 10, 1
	};
	
	Pattern detect_pattern(const GomokuBoard& board, int x, int y, int dx, int dy) const;
};

