#include "chessanalyse/bitboard.hpp"

namespace chessanalyse::bb {

std::array<Bitboard, 64> knight_attacks{};
std::array<Bitboard, 64> king_attacks{};
std::array<std::array<Bitboard, 64>, 2> pawn_attacks{};

static bool initialized = false;

void init() {
    if (initialized) return;
    initialized = true;

    for (int s = 0; s < 64; ++s) {
        Bitboard b = bb_of(static_cast<Square>(s));

        // Knights
        Bitboard kn = 0;
        kn |= (b << 17) & ~FILE_A;
        kn |= (b << 15) & ~FILE_H;
        kn |= (b << 10) & ~(FILE_A | FILE_B);
        kn |= (b << 6)  & ~(FILE_G | FILE_H);
        kn |= (b >> 17) & ~FILE_H;
        kn |= (b >> 15) & ~FILE_A;
        kn |= (b >> 10) & ~(FILE_G | FILE_H);
        kn |= (b >> 6)  & ~(FILE_A | FILE_B);
        knight_attacks[s] = kn;

        // Kings
        Bitboard kg = 0;
        kg |= (b << 8) | (b >> 8);
        kg |= ((b << 1) | (b << 9) | (b >> 7)) & ~FILE_A;
        kg |= ((b >> 1) | (b >> 9) | (b << 7)) & ~FILE_H;
        king_attacks[s] = kg;

        // Pawns
        pawn_attacks[WHITE][s] = ((b << 9) & ~FILE_A) | ((b << 7) & ~FILE_H);
        pawn_attacks[BLACK][s] = ((b >> 7) & ~FILE_A) | ((b >> 9) & ~FILE_H);
    }
}

static Bitboard ray_attacks(Square s, Bitboard occupied, int df, int dr) {
    Bitboard attacks = 0;
    int f = file_of(s) + df;
    int r = rank_of(s) + dr;
    while (f >= 0 && f < 8 && r >= 0 && r < 8) {
        Bitboard sq_bb = bb_of(make_square(f, r));
        attacks |= sq_bb;
        if (occupied & sq_bb) break;
        f += df;
        r += dr;
    }
    return attacks;
}

Bitboard bishop_attacks(Square s, Bitboard occupied) {
    return ray_attacks(s, occupied, 1, 1) |
           ray_attacks(s, occupied, 1, -1) |
           ray_attacks(s, occupied, -1, 1) |
           ray_attacks(s, occupied, -1, -1);
}

Bitboard rook_attacks(Square s, Bitboard occupied) {
    return ray_attacks(s, occupied, 1, 0) |
           ray_attacks(s, occupied, -1, 0) |
           ray_attacks(s, occupied, 0, 1) |
           ray_attacks(s, occupied, 0, -1);
}

Bitboard queen_attacks(Square s, Bitboard occupied) {
    return bishop_attacks(s, occupied) | rook_attacks(s, occupied);
}

} // namespace chessanalyse::bb
