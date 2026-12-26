#pragma once

#include "types.hpp"
#include <string>

namespace chessanalyse {

enum MoveFlags : uint8_t {
    QUIET            = 0,
    DOUBLE_PAWN_PUSH = 1,
    KING_CASTLE      = 2,
    QUEEN_CASTLE     = 3,
    CAPTURE          = 4,
    EP_CAPTURE       = 5,
    PROMOTION        = 8
};

struct Move {
    Square from = SQ_NONE;
    Square to = SQ_NONE;
    PieceType promotion = PIECE_TYPE_NONE;
    uint8_t flags = QUIET;

    bool is_null() const { return from == SQ_NONE || to == SQ_NONE; }
    bool is_capture() const { return (flags & CAPTURE) != 0; }
    bool is_en_passant() const { return flags == EP_CAPTURE; }
    bool is_promotion() const { return promotion != PIECE_TYPE_NONE; }
    bool is_castle() const { return flags == KING_CASTLE || flags == QUEEN_CASTLE; }

    bool operator==(const Move& other) const {
        return from == other.from && to == other.to &&
               promotion == other.promotion && flags == other.flags;
    }

    std::string to_uci() const {
        if (is_null()) return "0000";
        std::string s = square_to_string(from) + square_to_string(to);
        if (is_promotion()) {
            constexpr char promo_chars[] = { 'p', 'n', 'b', 'r', 'q', 'k' };
            s += promo_chars[promotion];
        }
        return s;
    }
};

} // namespace chessanalyse
