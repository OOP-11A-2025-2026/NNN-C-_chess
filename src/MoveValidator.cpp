#include "../include/MoveValidator.h"
#include <algorithm>
#include <cctype>
#include <cmath>

// ---- Input Validation ----

bool MoveValidator::isValidInput(const std::string& input) {
    if (input.empty()) {
        return false;
    }
    
    // Allow special command
    std::string lower = input;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    if (lower == "resign") {
        return true;
    }
    
    return isValidMove(input);
}

bool MoveValidator::isValidMove(const std::string& move) {
    if (move.length() != 4 && move.length() != 5) {
        return false;
    }
    
    std::string lower = move;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    
    // Validate "from" square
    char fromFile = lower[0];
    if (fromFile < 'a' || fromFile > 'h') return false;
    
    char fromRank = lower[1];
    if (fromRank < '1' || fromRank > '8') return false;
    
    // Validate "to" square
    char toFile = lower[2];
    if (toFile < 'a' || toFile > 'h') return false;
    
    char toRank = lower[3];
    if (toRank < '1' || toRank > '8') return false;
    
    // Piece promotion
    if (move.length() == 5) {
        char promo = std::tolower(lower[4]);
        if (promo != 'q' && promo != 'r' && promo != 'b' && promo != 'n') {
            return false;
        }
    }
    
    return true;
}

// ---- Coordinate Conversion Helpers ----

int MoveValidator::fileToCol(char file) {
    return std::tolower(file) - 'a';
}

int MoveValidator::rankToRow(char rank) {
    return rank - '1';
}

char MoveValidator::colToFile(int col) {
    return static_cast<char>('a' + col);
}

char MoveValidator::rowToRank(int row) {
    return static_cast<char>('1' + row);
}

char MoveValidator::getPromotionPiece(const std::string& move) {
    if (move.length() != 5) {
        return '\0';
    }
    return std::tolower(move[4]);
}

// ---- Castling Rights ----

void MoveValidator::updateCastlingRights(Piece piece, int fromRow, int fromCol,
                                         bool& whiteKingSide, bool& whiteQueenSide,
                                         bool& blackKingSide, bool& blackQueenSide) {
    switch (piece) {
        case Piece::WHITE_KING:
            whiteKingSide = false;
            whiteQueenSide = false;
            break;
            
        case Piece::BLACK_KING:
            blackKingSide = false;
            blackQueenSide = false;
            break;
            
        case Piece::WHITE_ROOK:
            if (fromRow == 0 && fromCol == 0) {
                whiteQueenSide = false;
            } else if (fromRow == 0 && fromCol == 7) {
                whiteKingSide = false;
            }
            break;
            
        case Piece::BLACK_ROOK:
            if (fromRow == 7 && fromCol == 0) {
                blackQueenSide = false;
            } else if (fromRow == 7 && fromCol == 7) {
                blackKingSide = false;
            }
            break;
            
        default:
            break;
    }
}

// ---- Move Legality ----

bool MoveValidator::isLegalMove(const Piece board[8][8], const std::string& move,
                                bool isWhiteTurn,
                                bool whiteKingSide, bool whiteQueenSide,
                                bool blackKingSide, bool blackQueenSide,
                                const std::optional<std::pair<int, int>>& enPassantSquare) {
    if (!isValidMove(move)) {
        return false;
    }
    
    std::string lower = move;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    
    int fromCol = fileToCol(lower[0]);
    int fromRow = rankToRow(lower[1]);
    int toCol = fileToCol(lower[2]);
    int toRow = rankToRow(lower[3]);
    
    Piece piece = board[fromRow][fromCol];
    Piece destination = board[toRow][toCol];
    
    // Must move an actual piece
    if (piece == Piece::EMPTY) {
        return false;
    }
    
    // Must move the correct color for the current turn
    if (isWhiteTurn && !isWhitePiece(piece)) {
        return false;
    }
    if (!isWhiteTurn && !isBlackPiece(piece)) {
        return false;
    }
    
    // Destination square rules
    if (destination != Piece::EMPTY) {
        // Can't capture your own piece
        if (isWhiteTurn && isWhitePiece(destination)) {
            return false;
        }
        if (!isWhiteTurn && isBlackPiece(destination)) {
            return false;
        }
        
        // Can't capture the king
        if (destination == Piece::WHITE_KING || destination == Piece::BLACK_KING) {
            return false;
        }
    }
    
    // Piece movement rules
    if (!canPieceMove(piece, fromRow, fromCol, toRow, toCol, board,
                      isWhiteTurn, whiteKingSide, whiteQueenSide,
                      blackKingSide, blackQueenSide, enPassantSquare)) {
        return false;
    }
    
    // Check if move leaves king in check
    if (isMoveLeavingKingInCheck(board, move, isWhiteTurn, enPassantSquare)) {
        return false;
    }
    
    return true;
}

bool MoveValidator::canPieceMove(Piece piece, int fromRow, int fromCol,
                                 int toRow, int toCol, const Piece board[8][8],
                                 bool isWhiteTurn,
                                 bool whiteKingSide, bool whiteQueenSide,
                                 bool blackKingSide, bool blackQueenSide,
                                 const std::optional<std::pair<int, int>>& enPassantSquare) {
    int rowDiff = std::abs(toRow - fromRow);
    int colDiff = std::abs(toCol - fromCol);
    
    switch (piece) {
        case Piece::WHITE_PAWN:
            return canPawnMove(fromRow, fromCol, toRow, toCol, board, true, enPassantSquare);
            
        case Piece::BLACK_PAWN:
            return canPawnMove(fromRow, fromCol, toRow, toCol, board, false, enPassantSquare);
            
        case Piece::WHITE_KNIGHT:
        case Piece::BLACK_KNIGHT:
            return isKnightMove(rowDiff, colDiff);
            
        case Piece::WHITE_BISHOP:
        case Piece::BLACK_BISHOP:
            return isBishopMove(rowDiff, colDiff) && isPathClear(fromRow, fromCol, toRow, toCol, board);
            
        case Piece::WHITE_ROOK:
        case Piece::BLACK_ROOK:
            return isRookMove(rowDiff, colDiff) && isPathClear(fromRow, fromCol, toRow, toCol, board);
            
        case Piece::WHITE_QUEEN:
        case Piece::BLACK_QUEEN:
            return isQueenMove(rowDiff, colDiff) && isPathClear(fromRow, fromCol, toRow, toCol, board);
            
        case Piece::WHITE_KING:
        case Piece::BLACK_KING:
            if (isKingMove(rowDiff, colDiff)) {
                return true;
            }
            // Check for castling
            return isCastlingMove(fromRow, fromCol, toRow, toCol, board, piece,
                                  whiteKingSide, whiteQueenSide, blackKingSide, blackQueenSide);
            
        default:
            return false;
    }
}

bool MoveValidator::canPawnMove(int fromRow, int fromCol, int toRow, int toCol,
                                const Piece board[8][8], bool isWhite,
                                const std::optional<std::pair<int, int>>& enPassantSquare) {
    int direction = isWhite ? 1 : -1;
    int startRow = isWhite ? 1 : 6;
    
    int rowDiff = toRow - fromRow;
    int colDiff = toCol - fromCol;
    
    // Standard one-step forward
    if (colDiff == 0 && rowDiff == direction) {
        return board[toRow][toCol] == Piece::EMPTY;
    }
    
    // Two-step forward from starting position
    if (colDiff == 0 && fromRow == startRow && rowDiff == 2 * direction) {
        int middleRow = fromRow + direction;
        return board[middleRow][fromCol] == Piece::EMPTY && 
               board[toRow][toCol] == Piece::EMPTY;
    }
    
    // Diagonal capture
    if (std::abs(colDiff) == 1 && rowDiff == direction) {
        Piece target = board[toRow][toCol];
        
        // Normal capture
        if (target != Piece::EMPTY) {
            if (isWhite && isBlackPiece(target)) return true;
            if (!isWhite && isWhitePiece(target)) return true;
        }
        
        // En passant capture
        if (enPassantSquare.has_value()) {
            if (toRow == enPassantSquare->first && toCol == enPassantSquare->second) {
                return true;
            }
        }
    }
    
    return false;
}

// ---- Piece Movement Shape Checks ----

bool MoveValidator::isKnightMove(int rowDiff, int colDiff) {
    return (rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2);
}

bool MoveValidator::isBishopMove(int rowDiff, int colDiff) {
    return rowDiff == colDiff && rowDiff > 0;
}

bool MoveValidator::isRookMove(int rowDiff, int colDiff) {
    return (rowDiff == 0 && colDiff > 0) || (colDiff == 0 && rowDiff > 0);
}

bool MoveValidator::isQueenMove(int rowDiff, int colDiff) {
    return isBishopMove(rowDiff, colDiff) || isRookMove(rowDiff, colDiff);
}

bool MoveValidator::isKingMove(int rowDiff, int colDiff) {
    return rowDiff <= 1 && colDiff <= 1 && (rowDiff + colDiff > 0);
}

bool MoveValidator::isCastlingMove(int fromRow, int fromCol, int toRow, int toCol,
                                   const Piece board[8][8], Piece king,
                                   bool whiteKingSide, bool whiteQueenSide,
                                   bool blackKingSide, bool blackQueenSide) {
    bool isWhite = (king == Piece::WHITE_KING);
    int expectedRow = isWhite ? 0 : 7;
    
    // King must be on correct starting square
    if (fromRow != expectedRow || fromCol != 4) {
        return false;
    }
    
    // Must be moving horizontally by 2 squares
    if (toRow != fromRow) {
        return false;
    }
    
    int colDiff = toCol - fromCol;
    
    // Kingside castling
    if (colDiff == 2) {
        if (isWhite && !whiteKingSide) return false;
        if (!isWhite && !blackKingSide) return false;
        
        // Check rook is present
        Piece expectedRook = isWhite ? Piece::WHITE_ROOK : Piece::BLACK_ROOK;
        if (board[expectedRow][7] != expectedRook) return false;
        
        // Check path is clear (f and g files)
        if (board[expectedRow][5] != Piece::EMPTY || 
            board[expectedRow][6] != Piece::EMPTY) {
            return false;
        }
        
        // King cannot be in check
        if (isKingInCheckOnBoard(board, isWhite)) {
            return false;
        }
        
        // King cannot pass through or end in check
        // Check f1/f8
        Piece tempBoard[8][8];
        copyBoard(board, tempBoard);
        tempBoard[expectedRow][4] = Piece::EMPTY;
        tempBoard[expectedRow][5] = king;
        if (isKingInCheckOnBoard(tempBoard, isWhite)) {
            return false;
        }
        
        // Check g1/g8
        tempBoard[expectedRow][5] = Piece::EMPTY;
        tempBoard[expectedRow][6] = king;
        if (isKingInCheckOnBoard(tempBoard, isWhite)) {
            return false;
        }
        
        return true;
    }
    
    // Queenside castling
    if (colDiff == -2) {
        if (isWhite && !whiteQueenSide) return false;
        if (!isWhite && !blackQueenSide) return false;
        
        // Check rook is present
        Piece expectedRook = isWhite ? Piece::WHITE_ROOK : Piece::BLACK_ROOK;
        if (board[expectedRow][0] != expectedRook) return false;
        
        // Check path is clear (b, c, d files)
        if (board[expectedRow][1] != Piece::EMPTY || 
            board[expectedRow][2] != Piece::EMPTY ||
            board[expectedRow][3] != Piece::EMPTY) {
            return false;
        }
        
        // King cannot be in check
        if (isKingInCheckOnBoard(board, isWhite)) {
            return false;
        }
        
        // King cannot pass through or end in check
        // Check d1/d8
        Piece tempBoard[8][8];
        copyBoard(board, tempBoard);
        tempBoard[expectedRow][4] = Piece::EMPTY;
        tempBoard[expectedRow][3] = king;
        if (isKingInCheckOnBoard(tempBoard, isWhite)) {
            return false;
        }
        
        // Check c1/c8
        tempBoard[expectedRow][3] = Piece::EMPTY;
        tempBoard[expectedRow][2] = king;
        if (isKingInCheckOnBoard(tempBoard, isWhite)) {
            return false;
        }
        
        return true;
    }
    
    return false;
}

bool MoveValidator::isPathClear(int fromRow, int fromCol, int toRow, int toCol,
                                const Piece board[8][8]) {
    int rowStep = 0;
    int colStep = 0;
    
    if (toRow > fromRow) rowStep = 1;
    else if (toRow < fromRow) rowStep = -1;
    
    if (toCol > fromCol) colStep = 1;
    else if (toCol < fromCol) colStep = -1;
    
    int currentRow = fromRow + rowStep;
    int currentCol = fromCol + colStep;
    
    while (currentRow != toRow || currentCol != toCol) {
        if (board[currentRow][currentCol] != Piece::EMPTY) {
            return false;
        }
        currentRow += rowStep;
        currentCol += colStep;
    }
    
    return true;
}

bool MoveValidator::isMoveLeavingKingInCheck(const Piece board[8][8], const std::string& move,
                                              bool isWhiteTurn,
                                              const std::optional<std::pair<int, int>>& enPassantSquare) {
    std::string lower = move;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    
    int fromCol = fileToCol(lower[0]);
    int fromRow = rankToRow(lower[1]);
    int toCol = fileToCol(lower[2]);
    int toRow = rankToRow(lower[3]);
    
    // Copy board and simulate move
    Piece tempBoard[8][8];
    copyBoard(board, tempBoard);
    
    Piece piece = tempBoard[fromRow][fromCol];
    
    // Handle en passant capture
    if ((piece == Piece::WHITE_PAWN || piece == Piece::BLACK_PAWN) &&
        tempBoard[toRow][toCol] == Piece::EMPTY && fromCol != toCol) {
        // En passant - remove captured pawn
        int capturedRow = fromRow;
        tempBoard[capturedRow][toCol] = Piece::EMPTY;
    }
    
    // Handle castling - also move the rook
    if ((piece == Piece::WHITE_KING || piece == Piece::BLACK_KING) &&
        std::abs(toCol - fromCol) == 2) {
        int row = fromRow;
        if (toCol == 6) { // Kingside
            tempBoard[row][5] = tempBoard[row][7];
            tempBoard[row][7] = Piece::EMPTY;
        } else if (toCol == 2) { // Queenside
            tempBoard[row][3] = tempBoard[row][0];
            tempBoard[row][0] = Piece::EMPTY;
        }
    }
    
    // Make the move
    tempBoard[fromRow][fromCol] = Piece::EMPTY;
    
    // Handle promotion
    char promo = getPromotionPiece(move);
    if (promo != '\0') {
        if (isWhiteTurn) {
            switch (promo) {
                case 'q': tempBoard[toRow][toCol] = Piece::WHITE_QUEEN; break;
                case 'r': tempBoard[toRow][toCol] = Piece::WHITE_ROOK; break;
                case 'b': tempBoard[toRow][toCol] = Piece::WHITE_BISHOP; break;
                case 'n': tempBoard[toRow][toCol] = Piece::WHITE_KNIGHT; break;
                default: tempBoard[toRow][toCol] = piece; break;
            }
        } else {
            switch (promo) {
                case 'q': tempBoard[toRow][toCol] = Piece::BLACK_QUEEN; break;
                case 'r': tempBoard[toRow][toCol] = Piece::BLACK_ROOK; break;
                case 'b': tempBoard[toRow][toCol] = Piece::BLACK_BISHOP; break;
                case 'n': tempBoard[toRow][toCol] = Piece::BLACK_KNIGHT; break;
                default: tempBoard[toRow][toCol] = piece; break;
            }
        }
    } else {
        tempBoard[toRow][toCol] = piece;
    }
    
    // Check if our king is in check after the move
    return isKingInCheckOnBoard(tempBoard, isWhiteTurn);
}

// ---- Check Detection ----

bool MoveValidator::isKingInCheckOnBoard(const Piece board[8][8], bool forWhiteKing) {
    // Find king position
    int kingRow = -1, kingCol = -1;
    Piece targetKing = forWhiteKing ? Piece::WHITE_KING : Piece::BLACK_KING;
    
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (board[row][col] == targetKing) {
                kingRow = row;
                kingCol = col;
                break;
            }
        }
        if (kingRow != -1) break;
    }
    
    if (kingRow == -1) {
        return false; // King not found (shouldn't happen)
    }
    
    // Check if any enemy piece can attack the king
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Piece piece = board[row][col];
            
            if (piece == Piece::EMPTY) continue;
            
            // Skip our own pieces
            if (forWhiteKing && isWhitePiece(piece)) continue;
            if (!forWhiteKing && isBlackPiece(piece)) continue;
            
            // Check if this enemy piece can attack the king
            if (canPieceAttackSquare(piece, row, col, kingRow, kingCol, board)) {
                return true;
            }
        }
    }
    
    return false;
}

bool MoveValidator::isSquareUnderAttack(const Piece board[8][8], int row, int col, bool byWhite) {
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            Piece piece = board[r][c];
            
            if (piece == Piece::EMPTY) continue;
            
            if (byWhite && !isWhitePiece(piece)) continue;
            if (!byWhite && !isBlackPiece(piece)) continue;
            
            if (canPieceAttackSquare(piece, r, c, row, col, board)) {
                return true;
            }
        }
    }
    
    return false;
}

bool MoveValidator::canPieceAttackSquare(Piece piece, int fromRow, int fromCol,
                                          int toRow, int toCol, const Piece board[8][8]) {
    int rowDiff = std::abs(toRow - fromRow);
    int colDiff = std::abs(toCol - fromCol);
    
    switch (piece) {
        case Piece::WHITE_PAWN:
            // Pawns attack diagonally forward
            return (toRow - fromRow == 1) && colDiff == 1;
            
        case Piece::BLACK_PAWN:
            return (fromRow - toRow == 1) && colDiff == 1;
            
        case Piece::WHITE_KNIGHT:
        case Piece::BLACK_KNIGHT:
            return isKnightMove(rowDiff, colDiff);
            
        case Piece::WHITE_BISHOP:
        case Piece::BLACK_BISHOP:
            return isBishopMove(rowDiff, colDiff) && isPathClear(fromRow, fromCol, toRow, toCol, board);
            
        case Piece::WHITE_ROOK:
        case Piece::BLACK_ROOK:
            return isRookMove(rowDiff, colDiff) && isPathClear(fromRow, fromCol, toRow, toCol, board);
            
        case Piece::WHITE_QUEEN:
        case Piece::BLACK_QUEEN:
            return isQueenMove(rowDiff, colDiff) && isPathClear(fromRow, fromCol, toRow, toCol, board);
            
        case Piece::WHITE_KING:
        case Piece::BLACK_KING:
            return isKingMove(rowDiff, colDiff);
            
        default:
            return false;
    }
}

// ---- Legal Move Generation ----

std::vector<std::string> MoveValidator::getAllLegalMoves(const Piece board[8][8],
                                                          bool isWhiteTurn,
                                                          bool whiteKingSide, bool whiteQueenSide,
                                                          bool blackKingSide, bool blackQueenSide,
                                                          const std::optional<std::pair<int, int>>& enPassantSquare) {
    std::vector<std::string> legalMoves;
    
    for (int fromRow = 0; fromRow < 8; fromRow++) {
        for (int fromCol = 0; fromCol < 8; fromCol++) {
            Piece piece = board[fromRow][fromCol];
            
            if (piece == Piece::EMPTY) continue;
            
            // Only consider pieces of the current player
            if (isWhiteTurn && !isWhitePiece(piece)) continue;
            if (!isWhiteTurn && !isBlackPiece(piece)) continue;
            
            // Try all destination squares
            for (int toRow = 0; toRow < 8; toRow++) {
                for (int toCol = 0; toCol < 8; toCol++) {
                    std::string move;
                    move += colToFile(fromCol);
                    move += rowToRank(fromRow);
                    move += colToFile(toCol);
                    move += rowToRank(toRow);
                    
                    // Handle pawn promotion
                    bool isPawn = (piece == Piece::WHITE_PAWN || piece == Piece::BLACK_PAWN);
                    bool isPromotionRank = (isWhiteTurn && toRow == 7) || (!isWhiteTurn && toRow == 0);
                    
                    if (isPawn && isPromotionRank) {
                        // Try all promotion pieces
                        const char promos[] = {'q', 'r', 'b', 'n'};
                        for (char promo : promos) {
                            std::string promoMove = move + promo;
                            if (isLegalMove(board, promoMove, isWhiteTurn,
                                           whiteKingSide, whiteQueenSide,
                                           blackKingSide, blackQueenSide, enPassantSquare)) {
                                legalMoves.push_back(promoMove);
                            }
                        }
                    } else {
                        if (isLegalMove(board, move, isWhiteTurn,
                                       whiteKingSide, whiteQueenSide,
                                       blackKingSide, blackQueenSide, enPassantSquare)) {
                            legalMoves.push_back(move);
                        }
                    }
                }
            }
        }
    }
    
    return legalMoves;
}

// ---- Helper ----

void MoveValidator::copyBoard(const Piece source[8][8], Piece dest[8][8]) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            dest[row][col] = source[row][col];
        }
    }
}
