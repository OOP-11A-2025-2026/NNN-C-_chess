#ifndef MOVEVALIDATOR_H
#define MOVEVALIDATOR_H

#include "Piece.h"
#include <string>
#include <vector>
#include <optional>
#include <utility>

// Forward declaration
class ChessGame;

/**
 * MoveValidator - Handles all move validation logic for the chess game.
 * 
 * Validates:
 *  - Move format (coordinate notation like "e2e4" or "e7e8q")
 *  - Piece-specific movement rules
 *  - Path clearing for sliding pieces
 *  - Castling conditions
 *  - En passant
 *  - King safety (moves that leave king in check are illegal)
 */
class MoveValidator {
public:
    // ---- Input Validation ----
    
    /**
     * Top-level input validator for the console UI.
     * Accepts either:
     *  - the special command "resign", or
     *  - a coordinate chess move (like "e2e4" or "e7e8q").
     */
    static bool isValidInput(const std::string& input);
    
    /**
     * Validates coordinate move format:
     *  - 4 chars: from-file, from-rank, to-file, to-rank (like "e2e4")
     *  - 5 chars: same + promotion piece (like "e7e8q")
     */
    static bool isValidMove(const std::string& move);
    
    // ---- Coordinate Conversion Helpers ----
    
    static int fileToCol(char file);
    static int rankToRow(char rank);
    static char colToFile(int col);
    static char rowToRank(int row);
    
    /**
     * Returns the promotion piece character if present (move length 5),
     * otherwise returns '\0'.
     */
    static char getPromotionPiece(const std::string& move);
    
    // ---- Castling Rights ----
    
    /**
     * Updates castling rights when a king or rook moves.
     */
    static void updateCastlingRights(Piece piece, int fromRow, int fromCol,
                                     bool& whiteKingSide, bool& whiteQueenSide,
                                     bool& blackKingSide, bool& blackQueenSide);
    
    // ---- Move Legality ----
    
    /**
     * Full legality check for a move.
     * Checks:
     *  - correct move format
     *  - moving your own piece
     *  - not capturing your own piece
     *  - disallow capturing the king directly
     *  - piece-specific movement rules (including en passant + castling pattern)
     *  - the move must not leave your king in check
     */
    static bool isLegalMove(const Piece board[8][8], const std::string& move,
                           bool isWhiteTurn,
                           bool whiteKingSide, bool whiteQueenSide,
                           bool blackKingSide, bool blackQueenSide,
                           const std::optional<std::pair<int, int>>& enPassantSquare);
    
    /**
     * Checks whether the given king is currently in check on the provided board.
     */
    static bool isKingInCheckOnBoard(const Piece board[8][8], bool forWhiteKing);
    
    /**
     * Checks if a specific square is under attack by the specified color.
     */
    static bool isSquareUnderAttack(const Piece board[8][8], int row, int col, bool byWhite);
    
    /**
     * Generates all legal moves for the side to move.
     */
    static std::vector<std::string> getAllLegalMoves(const Piece board[8][8],
                                                     bool isWhiteTurn,
                                                     bool whiteKingSide, bool whiteQueenSide,
                                                     bool blackKingSide, bool blackQueenSide,
                                                     const std::optional<std::pair<int, int>>& enPassantSquare);

private:
    // ---- Piece Movement Rules ----
    
    static bool canPieceMove(Piece piece, int fromRow, int fromCol,
                            int toRow, int toCol, const Piece board[8][8],
                            bool isWhiteTurn,
                            bool whiteKingSide, bool whiteQueenSide,
                            bool blackKingSide, bool blackQueenSide,
                            const std::optional<std::pair<int, int>>& enPassantSquare);
    
    static bool canPawnMove(int fromRow, int fromCol, int toRow, int toCol,
                           const Piece board[8][8], bool isWhite,
                           const std::optional<std::pair<int, int>>& enPassantSquare);
    
    static bool isKnightMove(int rowDiff, int colDiff);
    static bool isBishopMove(int rowDiff, int colDiff);
    static bool isRookMove(int rowDiff, int colDiff);
    static bool isQueenMove(int rowDiff, int colDiff);
    static bool isKingMove(int rowDiff, int colDiff);
    
    static bool isCastlingMove(int fromRow, int fromCol, int toRow, int toCol,
                              const Piece board[8][8], Piece king,
                              bool whiteKingSide, bool whiteQueenSide,
                              bool blackKingSide, bool blackQueenSide);
    
    static bool isPathClear(int fromRow, int fromCol, int toRow, int toCol,
                           const Piece board[8][8]);
    
    static bool isMoveLeavingKingInCheck(const Piece board[8][8], const std::string& move,
                                         bool isWhiteTurn,
                                         const std::optional<std::pair<int, int>>& enPassantSquare);
    
    static bool canPieceAttackSquare(Piece piece, int fromRow, int fromCol,
                                     int toRow, int toCol, const Piece board[8][8]);
    
    // Helper to copy board for simulation
    static void copyBoard(const Piece source[8][8], Piece dest[8][8]);
};

#endif // MOVEVALIDATOR_H
