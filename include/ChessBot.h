#ifndef CHESSBOT_H
#define CHESSBOT_H

#include "Piece.h"
#include <string>
#include <optional>
#include <utility>
#include <random>

/**
 * ChessBot - AI opponent for the chess game.
 * 
 * Uses minimax algorithm with alpha-beta pruning for move selection.
 * Difficulty levels 1-10:
 *  - Level 1: Random legal move selection
 *  - Levels 2-10: Minimax with increasing search depth
 */
class ChessBot {
public:
    /**
     * Creates a bot with a difficulty level from 1 to 10.
     * Values outside this range are clamped.
     */
    explicit ChessBot(int difficulty = 5);
    
    /**
     * Returns the bot's chosen move in coordinate notation (e.g., "e2e4", "e7e8q").
     * Returns empty string if no legal moves are available.
     */
    std::string getBestMove(const Piece board[8][8],
                           bool isWhiteTurn,
                           bool whiteKingSide, bool whiteQueenSide,
                           bool blackKingSide, bool blackQueenSide,
                           const std::optional<std::pair<int, int>>& enPassantSquare);
    
    /**
     * Get/set difficulty level (1-10)
     */
    int getDifficulty() const { return difficulty; }
    void setDifficulty(int level);

private:
    int difficulty;
    std::mt19937 rng;
    
    /**
     * Minimax search with alpha-beta pruning.
     */
    int minimax(Piece board[8][8],
               int depth,
               int alpha,
               int beta,
               bool maximizing,
               bool isWhiteTurn,
               bool whiteKingSide, bool whiteQueenSide,
               bool blackKingSide, bool blackQueenSide,
               const std::optional<std::pair<int, int>>& enPassantSquare);
    
    /**
     * Static evaluation function.
     * Positive = better for White, Negative = better for Black.
     */
    int evaluatePosition(const Piece board[8][8]);
    
    /**
     * Positional bonus for individual pieces.
     */
    int getPositionalBonus(Piece piece, int row, int col, bool isWhite);
    
    /**
     * Get piece value for material calculation.
     */
    int getPieceValue(Piece piece);
    
    /**
     * Simulate a move on the board (modifies board in place).
     */
    void simulateMove(Piece board[8][8], const std::string& move,
                     bool isWhiteTurn,
                     const std::optional<std::pair<int, int>>& enPassantSquare);
    
    /**
     * Copy board state.
     */
    void copyBoard(const Piece source[8][8], Piece dest[8][8]);
    
    /**
     * Check if king is in check (wrapper for check detection).
     */
    bool isKingInCheck(const Piece board[8][8], bool checkWhiteKing);
};

#endif // CHESSBOT_H
