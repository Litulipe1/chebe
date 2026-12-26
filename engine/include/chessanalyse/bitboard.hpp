#pragma once

#include "types.hpp"
#include <array>
#include <bit>

namespace chessanalyse {

constexpr Bitboard FILE_A = 0x0101010101010101ULL;
constexpr Bitboard FILE_B = FILE_A << 1;
constexpr Bitboard FILE_G = FILE_A << 6;
constexpr Bitboard FILE_H = FILE_A << 7;

constexpr Bitboard bb_of(Square s) { return 1ULL << s; }

inline int popcount(Bitboard b) { return std::popcount(b); }

inline Square lsb(Bitboard b) {
    return static_cast<Square>(std::countr_zero(b));
}

inline Square pop_lsb(Bitboard& b) {
    Square s = lsb(b);
    b &= b - 1;
    return s;
}

namespace bb {

void init();

extern std::array<Bitboard, 64> knight_attacks;
extern std::array<Bitboard, 64> king_attacks;
extern std::array<std::array<Bitboard, 64>, 2> pawn_attacks;

Bitboard bishop_attacks(Square s, Bitboard occupied);
Bitboard rook_attacks(Square s, Bitboard occupied);
Bitboard queen_attacks(Square s, Bitboard occupied);

} // namespace bb
} // namespace chessanalyse
