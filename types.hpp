#pragma once

#include <cstdint>
#include <string>

namespace chessanalyse {

using Bitboard = uint64_t;

enum Color : uint8_t {
    WHITE = 0,
    BLACK = 1,
    COLOR_NONE = 2
};

constexpr Color operator~(Color c) {
    return c == WHITE ? BLACK : WHITE;
}

enum PieceType : uint8_t {
    PAWN = 0,
    KNIGHT = 1,
    BISHOP = 2,
    ROOK = 3,
    QUEEN = 4,
    KING = 5,
    PIECE_TYPE_NONE = 6
};

enum Piece : uint8_t {
    W_PAWN = 0, W_KNIGHT, W_BISHOP, W_ROOK, W_QUEEN, W_KING,
    B_PAWN = 6, B_KNIGHT, B_BISHOP, B_ROOK, B_QUEEN, B_KING,
    NO_PIECE = 12
};

constexpr Piece make_piece(Color c, PieceType pt) {
    return static_cast<Piece>(static_cast<int>(c) * 6 + static_cast<int>(pt));
}

constexpr Color piece_color(Piece p) {
    return p < 6 ? WHITE : (p < 12 ? BLACK : COLOR_NONE);
}

constexpr PieceType piece_type(Piece p) {
    return p < 12 ? static_cast<PieceType>(p % 6) : PIECE_TYPE_NONE;
}

enum Square : uint8_t {
    A1 = 0, B1, C1, D1, E1, F1, G1, H1,
    A2, B2, C2, D2, E2, F2, G2, H2,
    A3, B3, C3, D3, E3, F3, G3, H3,
    A4, B4, C4, D4, E4, F4, G4, H4,
    A5, B5, C5, D5, E5, F5, G5, H5,
    A6, B6, C6, D6, E6, F6, G6, H6,
    A7, B7, C7, D7, E7, F7, G7, H7,
    A8, B8, C8, D8, E8, F8, G8, H8,
    SQ_NONE = 64
};

constexpr int file_of(Square s) { return s & 7; }
constexpr int rank_of(Square s) { return s >> 3; }
constexpr Square make_square(int file, int rank) { return static_cast<Square>(rank * 8 + file); }

enum CastlingRights : uint8_t {
    NO_CASTLING = 0,
    WHITE_OO    = 1 << 0,
    WHITE_OOO   = 1 << 1,
    BLACK_OO    = 1 << 2,
    BLACK_OOO   = 1 << 3
};

inline std::string square_to_string(Square s) {
    if (s == SQ_NONE) return "-";
    std::string str;
    str += static_cast<char>('a' + file_of(s));
    str += static_cast<char>('1' + rank_of(s));
    return str;
}

inline Square string_to_square(const std::string& str) {
    if (str.size() != 2) return SQ_NONE;
    int f = str[0] - 'a';
    int r = str[1] - '1';
    if (f < 0 || f > 7 || r < 0 || r > 7) return SQ_NONE;
    return make_square(f, r);
}

} // namespace chessanalyse
