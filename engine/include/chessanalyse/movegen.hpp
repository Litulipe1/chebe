#pragma once

#include "board.hpp"
#include "move.hpp"
#include <vector>

namespace chessanalyse {

void generate_pseudo_legal_moves(const Board& board, std::vector<Move>& moves);
void generate_legal_moves(Board& board, std::vector<Move>& moves);

bool is_checkmate(Board& board);
bool is_stalemate(Board& board);
bool is_draw(Board& board);

} // namespace chessanalyse
