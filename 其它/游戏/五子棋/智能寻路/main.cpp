
#include "gomoku_board.hpp"
#include "evaluator.hpp"
#include "ai_engine.hpp"
#include <iostream>
#include <chrono>

void print_board(const GomokuBoard& board) {
	for (int x = 0; x < GomokuBoard::SIZE; ++x) {
		for (int y = 0; y < GomokuBoard::SIZE; ++y) {
			switch (board.at(x, y)) {
				case Player::BLACK: std::cout << "¡ð "; break;
				case Player::WHITE: std::cout << "¡ñ "; break;
				default: std::cout << "+ "; break;
			}
		}
		std::cout << "\n";
	}
}

int main() {
	GomokuBoard board;
	PatternEvaluator evaluator;
	GomokuAI ai(board, evaluator);
	
	while (true) {
		print_board(board);
		
		if (board.current_player() == Player::BLACK) {
			int x, y;
			std::cout << "Your move (x y): ";
			std::cin >> x >> y;
			if (!board.make_move(x, y)) {
				std::cout << "Invalid move!\n";
				continue;
			}
		} else {
			auto start = std::chrono::high_resolution_clock::now();
			auto [x, y] = ai.find_best_move();
			auto end = std::chrono::high_resolution_clock::now();
			
			board.make_move(x, y);
			std::cout << "AI moves: " << x << " " << y 
			<< " (took " << std::chrono::duration<double>(end-start).count() 
			<< "s)\n";
		}
		
		if (!board.move_history().empty()) {
			auto [x, y] = board.move_history().back();
			if (board.check_win(x, y)) {
				print_board(board);
				std::cout << (board.at(x, y) == Player::BLACK ? "You" : "AI") 
				<< " wins!\n";
				break;
			}
		}
	}
	return 0;
}

