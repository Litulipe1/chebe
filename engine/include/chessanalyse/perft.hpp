#pragma once

#include "board.hpp"
#include <cstdint>

namespace chessanalyse {

uint64_t perft(Board& board, int depth);

} // namespace chessanalyse
