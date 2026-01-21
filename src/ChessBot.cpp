#include "../include/ChessBot.h"
#include "../include/MoveValidator.h"
#include <algorithm>
#include <limits>
#include <cmath>

ChessBot::ChessBot(int difficulty) 
    : difficulty(std::clamp(difficulty, 1, 10)),
      rng(std::random_device{}()) {
}

void ChessBot::setDifficulty(int level) {
    difficulty = std::clamp(level, 1, 10);
}

std::string ChessBot::getBestMove(const Piece board[8][8],
                                  bool isWhiteTurn,
                                  bool whiteKingSide, bool whiteQueenSide,
                                  bool blackKingSide, bool blackQueenSide,
                                  const std::optional<std::pair<int, int>>& enPassantSquare) {
    
    std::vector<std::string> legalMoves = MoveValidator::getAllLegalMoves(
        board, isWhiteTurn, whiteKingSide, whiteQueenSide,
        blackKingSide, blackQueenSide, enPassantSquare
    );
    
    if (legalMoves.empty()) {
        return ""; // No moves available (checkmate/stalemate)
    }
    
    // Difficulty 1: Random move
    if (difficulty == 1) {
        std::uniform_int_distribution<size_t> dist(0, legalMoves.size() - 1);
        return legalMoves[dist(rng)];
    }
    
    // Higher difficulty: Minimax with increasing depth
    // diff 2 => depth 2, diff 10 => depth 4 (capped)
    int depth = std::min(difficulty / 2 + 1, 4);
    
    std::string bestMove;
    int bestScore = std::numeric_limits<int>::min();
    
    // Evaluate each legal move
    for (const std::string& move : legalMoves) {
        Piece newBoard[8][8];
        copyBoard(board, newBoard);
        
        // Simulate the move
        simulateMove(newBoard, move, isWhiteTurn, enPassantSquare);
        
        // Calculate new castling rights after move
        bool newWhiteKS = whiteKingSide;
        bool newWhiteQS = whiteQueenSide;
        bool newBlackKS = blackKingSide;
        bool newBlackQS = blackQueenSide;
        
        int fromCol = MoveValidator::fileToCol(move[0]);
        int fromRow = MoveValidator::rankToRow(move[1]);
        Piece piece = board[fromRow][fromCol];
        
        MoveValidator::updateCastlingRights(piece, fromRow, fromCol,
                                           newWhiteKS, newWhiteQS,
                                           newBlackKS, newBlackQS);
        
        // Calculate new en passant square
        std::optional<std::pair<int, int>> newEnPassant = std::nullopt;
        int toRow = MoveValidator::rankToRow(move[3]);
        int toCol = MoveValidator::fileToCol(move[2]);
        
        if (piece == Piece::WHITE_PAWN && fromRow == 1 && toRow == 3) {
            newEnPassant = std::make_pair(2, toCol);
        } else if (piece == Piece::BLACK_PAWN && fromRow == 6 && toRow == 4) {
            newEnPassant = std::make_pair(5, toCol);
        }
        
        // Minimax evaluation (opponent's turn next)
        int score = minimax(newBoard, depth - 1,
                           std::numeric_limits<int>::min(),
                           std::numeric_limits<int>::max(),
                           !isWhiteTurn,  // Next player tries to maximize/minimize
                           !isWhiteTurn,
                           newWhiteKS, newWhiteQS,
                           newBlackKS, newBlackQS,
                           newEnPassant);
        
        // If we're playing as black, we want to minimize (so negate)
        if (!isWhiteTurn) {
            score = -score;
        }
        
        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }
    
    return bestMove;
}

int ChessBot::minimax(Piece board[8][8],
                     int depth,
                     int alpha,
                     int beta,
                     bool maximizing,
                     bool isWhiteTurn,
                     bool whiteKingSide, bool whiteQueenSide,
                     bool blackKingSide, bool blackQueenSide,
                     const std::optional<std::pair<int, int>>& enPassantSquare) {
    
    // Base case: reached max depth
    if (depth == 0) {
        return evaluatePosition(board);
    }
    
    std::vector<std::string> legalMoves = MoveValidator::getAllLegalMoves(
        board, isWhiteTurn, whiteKingSide, whiteQueenSide,
        blackKingSide, blackQueenSide, enPassantSquare
    );
    
    // Terminal node: no legal moves
    if (legalMoves.empty()) {
        if (isKingInCheck(board, isWhiteTurn)) {
            // Checkmate
            return maximizing ? -10000 : 10000;
        } else {
            // Stalemate
            return 0;
        }
    }
    
    if (maximizing) {
        int maxEval = std::numeric_limits<int>::min();
        
        for (const std::string& move : legalMoves) {
            Piece newBoard[8][8];
            copyBoard(board, newBoard);
            simulateMove(newBoard, move, isWhiteTurn, enPassantSquare);
            
            // Update castling rights
            bool newWhiteKS = whiteKingSide;
            bool newWhiteQS = whiteQueenSide;
            bool newBlackKS = blackKingSide;
            bool newBlackQS = blackQueenSide;
            
            int fromCol = MoveValidator::fileToCol(move[0]);
            int fromRow = MoveValidator::rankToRow(move[1]);
            Piece piece = board[fromRow][fromCol];
            
            MoveValidator::updateCastlingRights(piece, fromRow, fromCol,
                                               newWhiteKS, newWhiteQS,
                                               newBlackKS, newBlackQS);
            
            // Update en passant
            std::optional<std::pair<int, int>> newEnPassant = std::nullopt;
            int toRow = MoveValidator::rankToRow(move[3]);
            int toCol = MoveValidator::fileToCol(move[2]);
            
            if (piece == Piece::WHITE_PAWN && fromRow == 1 && toRow == 3) {
                newEnPassant = std::make_pair(2, toCol);
            } else if (piece == Piece::BLACK_PAWN && fromRow == 6 && toRow == 4) {
                newEnPassant = std::make_pair(5, toCol);
            }
            
            int eval = minimax(newBoard, depth - 1, alpha, beta, false,
                              !isWhiteTurn, newWhiteKS, newWhiteQS,
                              newBlackKS, newBlackQS, newEnPassant);
            
            maxEval = std::max(maxEval, eval);
            alpha = std::max(alpha, eval);
            
            if (beta <= alpha) break; // Alpha-beta pruning
        }
        
        return maxEval;
    } else {
        int minEval = std::numeric_limits<int>::max();
        
        for (const std::string& move : legalMoves) {
            Piece newBoard[8][8];
            copyBoard(board, newBoard);
            simulateMove(newBoard, move, isWhiteTurn, enPassantSquare);
            
            // Update castling rights
            bool newWhiteKS = whiteKingSide;
            bool newWhiteQS = whiteQueenSide;
            bool newBlackKS = blackKingSide;
            bool newBlackQS = blackQueenSide;
            
            int fromCol = MoveValidator::fileToCol(move[0]);
            int fromRow = MoveValidator::rankToRow(move[1]);
            Piece piece = board[fromRow][fromCol];
            
            MoveValidator::updateCastlingRights(piece, fromRow, fromCol,
                                               newWhiteKS, newWhiteQS,
                                               newBlackKS, newBlackQS);
            
            // Update en passant
            std::optional<std::pair<int, int>> newEnPassant = std::nullopt;
            int toRow = MoveValidator::rankToRow(move[3]);
            int toCol = MoveValidator::fileToCol(move[2]);
            
            if (piece == Piece::WHITE_PAWN && fromRow == 1 && toRow == 3) {
                newEnPassant = std::make_pair(2, toCol);
            } else if (piece == Piece::BLACK_PAWN && fromRow == 6 && toRow == 4) {
                newEnPassant = std::make_pair(5, toCol);
            }
            
            int eval = minimax(newBoard, depth - 1, alpha, beta, true,
                              !isWhiteTurn, newWhiteKS, newWhiteQS,
                              newBlackKS, newBlackQS, newEnPassant);
            
            minEval = std::min(minEval, eval);
            beta = std::min(beta, eval);
            
            if (beta <= alpha) break; // Alpha-beta pruning
        }
        
        return minEval;
    }
}

int ChessBot::evaluatePosition(const Piece board[8][8]) {
    int score = 0;
    
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Piece piece = board[row][col];
            
            if (piece == Piece::EMPTY) continue;
            
            // Material value
            score += getPieceValue(piece);
            
            // Positional bonus
            if (isWhitePiece(piece)) {
                score += getPositionalBonus(piece, row, col, true);
            } else {
                score -= getPositionalBonus(piece, row, col, false);
            }
        }
    }
    
    return score;
}

int ChessBot::getPieceValue(Piece piece) {
    switch (piece) {
        case Piece::WHITE_PAWN:   return 100;
        case Piece::WHITE_KNIGHT: return 320;
        case Piece::WHITE_BISHOP: return 330;
        case Piece::WHITE_ROOK:   return 500;
        case Piece::WHITE_QUEEN:  return 900;
        case Piece::WHITE_KING:   return 20000;
        
        case Piece::BLACK_PAWN:   return -100;
        case Piece::BLACK_KNIGHT: return -320;
        case Piece::BLACK_BISHOP: return -330;
        case Piece::BLACK_ROOK:   return -500;
        case Piece::BLACK_QUEEN:  return -900;
        case Piece::BLACK_KING:   return -20000;
        
        default: return 0;
    }
}

int ChessBot::getPositionalBonus(Piece piece, int row, int col, bool isWhite) {
    // Center control bonus: higher near the center
    double centerBonus = (3.0 - std::abs(3.5 - row)) + (3.0 - std::abs(3.5 - col));
    int bonus = static_cast<int>(centerBonus);
    
    switch (piece) {
        case Piece::WHITE_PAWN:
        case Piece::BLACK_PAWN:
            // Reward center + advancing pawns
            return bonus + (isWhite ? row : 7 - row) * 10;
            
        case Piece::WHITE_KNIGHT:
        case Piece::BLACK_KNIGHT:
            // Knights benefit strongly from central squares
            return bonus * 5;
            
        case Piece::WHITE_BISHOP:
        case Piece::BLACK_BISHOP:
            return bonus * 2;
            
        case Piece::WHITE_ROOK:
        case Piece::BLACK_ROOK:
            // Reward open files (edges often have open files)
            return (col == 0 || col == 7) ? 5 : 0;
            
        case Piece::WHITE_QUEEN:
        case Piece::BLACK_QUEEN:
            return bonus;
            
        case Piece::WHITE_KING:
        case Piece::BLACK_KING:
            // Penalize king in center (encourage castling/safety)
            return -bonus * 2;
            
        default:
            return 0;
    }
}

void ChessBot::simulateMove(Piece board[8][8], const std::string& move,
                           bool isWhiteTurn,
                           const std::optional<std::pair<int, int>>& enPassantSquare) {
    int fromCol = MoveValidator::fileToCol(move[0]);
    int fromRow = MoveValidator::rankToRow(move[1]);
    int toCol = MoveValidator::fileToCol(move[2]);
    int toRow = MoveValidator::rankToRow(move[3]);
    
    Piece piece = board[fromRow][fromCol];
    
    // Handle castling
    if ((piece == Piece::WHITE_KING || piece == Piece::BLACK_KING) &&
        std::abs(toCol - fromCol) == 2) {
        int row = fromRow;
        if (toCol == 6) { // Kingside
            board[row][5] = board[row][7];
            board[row][7] = Piece::EMPTY;
        } else if (toCol == 2) { // Queenside
            board[row][3] = board[row][0];
            board[row][0] = Piece::EMPTY;
        }
    }
    
    // Handle en passant capture
    if ((piece == Piece::WHITE_PAWN || piece == Piece::BLACK_PAWN) &&
        enPassantSquare.has_value() &&
        toRow == enPassantSquare->first && toCol == enPassantSquare->second) {
        // En passant - remove captured pawn
        int capturedRow = (piece == Piece::WHITE_PAWN) ? toRow - 1 : toRow + 1;
        board[capturedRow][toCol] = Piece::EMPTY;
    }
    
    // Make the move
    board[fromRow][fromCol] = Piece::EMPTY;
    
    // Handle promotion
    if (move.length() == 5) {
        char promo = std::tolower(move[4]);
        if (isWhiteTurn) {
            switch (promo) {
                case 'q': board[toRow][toCol] = Piece::WHITE_QUEEN; break;
                case 'r': board[toRow][toCol] = Piece::WHITE_ROOK; break;
                case 'b': board[toRow][toCol] = Piece::WHITE_BISHOP; break;
                case 'n': board[toRow][toCol] = Piece::WHITE_KNIGHT; break;
                default: board[toRow][toCol] = piece; break;
            }
        } else {
            switch (promo) {
                case 'q': board[toRow][toCol] = Piece::BLACK_QUEEN; break;
                case 'r': board[toRow][toCol] = Piece::BLACK_ROOK; break;
                case 'b': board[toRow][toCol] = Piece::BLACK_BISHOP; break;
                case 'n': board[toRow][toCol] = Piece::BLACK_KNIGHT; break;
                default: board[toRow][toCol] = piece; break;
            }
        }
    } else {
        board[toRow][toCol] = piece;
    }
}

void ChessBot::copyBoard(const Piece source[8][8], Piece dest[8][8]) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            dest[row][col] = source[row][col];
        }
    }
}

bool ChessBot::isKingInCheck(const Piece board[8][8], bool checkWhiteKing) {
    return MoveValidator::isKingInCheckOnBoard(board, checkWhiteKing);
}
