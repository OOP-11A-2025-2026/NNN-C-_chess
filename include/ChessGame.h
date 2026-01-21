#ifndef CHESSGAME_H
#define CHESSGAME_H

#include "Piece.h"
#include "MoveValidator.h"
#include "ChessBot.h"
#include <string>
#include <vector>
#include <optional>
#include <utility>
#include <memory>

class ChessGame {
public:
    ChessGame();
    
    // Board setup and display
    void initializeBoard();
    void displayBoard() const;
    
    // Move handling
    bool makeMove(const std::string& algebraicMove);
    bool executeMoveFromCoordinates(const std::string& coordMove);
    std::string convertAlgebraicToCoordinate(const std::string& algebraic);
    
    // Game flow
    void resign(bool isWhite);
    void offerDraw();
    bool acceptDraw();
    
    // State queries
    GameStatus getStatus() const { return status; }
    bool isWhiteTurn() const { return whiteTurn; }
    std::string getStatusString() const;
    
    // Board access for external use
    const Piece (*getBoard() const)[8] { return board; }
    
    // Validation methods (now properly implemented)
    bool isMoveLegal(const std::string& move) const;
    bool isSquareUnderAttack(int row, int col, bool byWhite) const;
    bool isInCheck(bool isWhite) const;
    bool isCheckmate(bool isWhite) const;
    bool isStalemate() const;
    std::vector<std::string> getAllLegalMoves() const;
    
    // Bot integration
    void enableBot(bool forBlack = true, int difficulty = 5);
    void disableBot();
    bool isBotEnabled() const { return botEnabled; }
    bool doesBotPlayWhite() const { return botEnabled && !botPlaysBlack; }
    std::string getBotMove();
    void makeBotMoveIfNeeded();
    
    // PGN stubs
    bool loadFromPGN(const std::string& filename);
    bool saveToPGN(const std::string& filename) const;

private:
    // Board state
    Piece board[8][8];
    bool whiteTurn;
    
    // Castling rights
    bool whiteKingsideCastle;
    bool whiteQueensideCastle;
    bool blackKingsideCastle;
    bool blackQueensideCastle;
    
    // En passant
    std::optional<std::pair<int, int>> enPassantSquare;
    
    // Game state
    GameStatus status;
    std::vector<std::string> moveHistory;
    bool drawOffered;
    
    // Bot
    bool botEnabled;
    bool botPlaysBlack;
    std::unique_ptr<ChessBot> bot;
    
    // Helper methods
    void updateEnPassant(int fromRow, int fromCol, int toRow, int toCol);
    void updateCastlingRights(int fromRow, int fromCol);
    bool parseCoordinateMove(const std::string& move, int& fromRow, int& fromCol, 
                            int& toRow, int& toCol, char& promotion);
    int fileToCol(char file) const;
    int rankToRow(char rank) const;
    char colToFile(int col) const;
    char rowToRank(int row) const;
    Piece findPiece(char pieceChar, int destRow, int destCol, 
                   char sourceFile, char sourceRank, bool isCapture);
};

#endif // CHESSGAME_H
