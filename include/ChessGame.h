#ifndef CHESSGAME_H
#define CHESSGAME_H

#include "Piece.h"
#include <string>
#include <vector>
#include <optional>
#include <utility>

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
    
    // Validation stubs (always return true/false)
    bool isMoveLegal(const std::string& move) const { return true; }
    bool isSquareUnderAttack(int row, int col, bool byWhite) const { return false; }
    bool isInCheck(bool isWhite) const { return false; }
    bool isCheckmate(bool isWhite) const { return false; }
    bool isStalemate() const { return false; }
    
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
