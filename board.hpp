#pragma once

#include "types.hpp"
#include "bitboard.hpp"
#include "move.hpp"
#include <array>
#include <string>
#include <vector>

namespace chessanalyse {

struct UndoState {
    Piece captured = NO_PIECE;
    uint8_t castling = NO_CASTLING;
    Square ep_square = SQ_NONE;
    int halfmove_clock = 0;
};

class Board {
public:
    static constexpr const char* START_FEN =
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

    Board();
    explicit Board(const std::string& fen);

    void set_fen(const std::string& fen);
    std::string to_fen() const;

    Piece piece_on(Square s) const { return mailbox_[s]; }
    Bitboard pieces(Color c, PieceType pt) const { return piece_bb_[make_piece(c, pt)]; }
    Bitboard occupancy(Color c) const { return color_bb_[c]; }
    Bitboard occupancy_all() const { return color_bb_[WHITE] | color_bb_[BLACK]; }
    Square king_square(Color c) const { return lsb(pieces(c, KING)); }

    Color side_to_move() const { return side_; }
    uint8_t castling_rights() const { return castling_; }
    Square ep_square() const { return ep_square_; }
    int halfmove_clock() const { return halfmove_clock_; }
    int fullmove_number() const { return fullmove_number_; }

    bool is_square_attacked(Square s, Color by_color) const;
    bool in_check(Color c) const { return is_square_attacked(king_square(c), ~c); }

    void make_move(const Move& m, UndoState& undo);
    void unmake_move(const Move& m, const UndoState& undo);

    bool is_draw_by_fifty_move() const { return halfmove_clock_ >= 100; }
    bool is_insufficient_material() const;

private:
    void clear();
    void put_piece(Piece p, Square s);
    void remove_piece(Square s);
    void move_piece(Square from, Square to);

    std::array<Piece, 64> mailbox_{};
    std::array<Bitboard, 12> piece_bb_{};
    std::array<Bitboard, 2> color_bb_{};

    Color side_ = WHITE;
    uint8_t castling_ = NO_CASTLING;
    Square ep_square_ = SQ_NONE;
    int halfmove_clock_ = 0;
    int fullmove_number_ = 1;
};

} // namespace chessanalyse
