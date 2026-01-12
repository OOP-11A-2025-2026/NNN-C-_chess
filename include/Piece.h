#ifndef PIECE_H
#define PIECE_H

#include <string>

enum class Piece {
    EMPTY,
    WHITE_PAWN,
    WHITE_KNIGHT,
    WHITE_BISHOP,
    WHITE_ROOK,
    WHITE_QUEEN,
    WHITE_KING,
    BLACK_PAWN,
    BLACK_KNIGHT,
    BLACK_BISHOP,
    BLACK_ROOK,
    BLACK_QUEEN,
    BLACK_KING
};

enum class GameStatus {
    ACTIVE,
    WHITE_WINS,
    BLACK_WINS,
    DRAW,
    RESIGNED
};

inline bool isWhitePiece(Piece p) {
    return p >= Piece::WHITE_PAWN && p <= Piece::WHITE_KING;
}

inline bool isBlackPiece(Piece p) {
    return p >= Piece::BLACK_PAWN && p <= Piece::BLACK_KING;
}

inline bool isEmpty(Piece p) {
    return p == Piece::EMPTY;
}

inline char pieceToChar(Piece p) {
    switch (p) {
        case Piece::WHITE_PAWN:   return 'P';
        case Piece::WHITE_KNIGHT: return 'N';
        case Piece::WHITE_BISHOP: return 'B';
        case Piece::WHITE_ROOK:   return 'R';
        case Piece::WHITE_QUEEN:  return 'Q';
        case Piece::WHITE_KING:   return 'K';
        case Piece::BLACK_PAWN:   return 'p';
        case Piece::BLACK_KNIGHT: return 'n';
        case Piece::BLACK_BISHOP: return 'b';
        case Piece::BLACK_ROOK:   return 'r';
        case Piece::BLACK_QUEEN:  return 'q';
        case Piece::BLACK_KING:   return 'k';
        default:                  return '.';
    }
}

// Unicode chess symbols
inline std::string pieceToUnicode(Piece p) {
    switch (p) {
        case Piece::WHITE_KING:   return "♔";
        case Piece::WHITE_QUEEN:  return "♕";
        case Piece::WHITE_ROOK:   return "♖";
        case Piece::WHITE_BISHOP: return "♗";
        case Piece::WHITE_KNIGHT: return "♘";
        case Piece::WHITE_PAWN:   return "♙";
        case Piece::BLACK_KING:   return "♚";
        case Piece::BLACK_QUEEN:  return "♛";
        case Piece::BLACK_ROOK:   return "♜";
        case Piece::BLACK_BISHOP: return "♝";
        case Piece::BLACK_KNIGHT: return "♞";
        case Piece::BLACK_PAWN:   return "♟";
        default:                  return " ";
    }
}

#endif // PIECE_H
