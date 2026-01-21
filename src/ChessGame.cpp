#include "../include/ChessGame.h"
#include "../include/MoveValidator.h"
#include <iostream>
#include <sstream>
#include <cctype>
#include <algorithm>
#include <fstream>
#include <ctime>
#include <iomanip>

ChessGame::ChessGame() 
    : whiteTurn(true), 
      whiteKingsideCastle(true),
      whiteQueensideCastle(true),
      blackKingsideCastle(true),
      blackQueensideCastle(true),
      enPassantSquare(std::nullopt),
      status(GameStatus::ACTIVE),
      drawOffered(false),
      botEnabled(false),
      botPlaysBlack(true),
      bot(nullptr) {
    initializeBoard();
}

void ChessGame::initializeBoard() {
    // Initialize empty board
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            board[row][col] = Piece::EMPTY;
        }
    }
    
    // Set up white pieces (row 0 = rank 1)
    board[0][0] = Piece::WHITE_ROOK;
    board[0][1] = Piece::WHITE_KNIGHT;
    board[0][2] = Piece::WHITE_BISHOP;
    board[0][3] = Piece::WHITE_QUEEN;
    board[0][4] = Piece::WHITE_KING;
    board[0][5] = Piece::WHITE_BISHOP;
    board[0][6] = Piece::WHITE_KNIGHT;
    board[0][7] = Piece::WHITE_ROOK;
    
    // Set up white pawns
    for (int col = 0; col < 8; col++) {
        board[1][col] = Piece::WHITE_PAWN;
    }
    
    // Set up black pieces (row 7 = rank 8)
    board[7][0] = Piece::BLACK_ROOK;
    board[7][1] = Piece::BLACK_KNIGHT;
    board[7][2] = Piece::BLACK_BISHOP;
    board[7][3] = Piece::BLACK_QUEEN;
    board[7][4] = Piece::BLACK_KING;
    board[7][5] = Piece::BLACK_BISHOP;
    board[7][6] = Piece::BLACK_KNIGHT;
    board[7][7] = Piece::BLACK_ROOK;
    
    // Set up black pawns
    for (int col = 0; col < 8; col++) {
        board[6][col] = Piece::BLACK_PAWN;
    }
}

void ChessGame::displayBoard() const {
    std::cout << "\n    a   b   c   d   e   f   g   h";
    std::cout << "\n  ╔═══╦═══╦═══╦═══╦═══╦═══╦═══╦═══╗\n";
    
    // Display from rank 8 to rank 1 (row 7 to row 0)
    for (int row = 7; row >= 0; row--) {
        std::cout << (row + 1) << " ║";
        for (int col = 0; col < 8; col++) {
            // Alternate square colors using background
            bool isLightSquare = (row + col) % 2 == 0;
            if (isLightSquare) {
                std::cout << " " << pieceToUnicode(board[row][col]) << " ";
            } else {
                std::cout << " " << pieceToUnicode(board[row][col]) << " ";
            }
            std::cout << "║";
        }
        std::cout << " " << (row + 1);
        if (row > 0) {
            std::cout << "\n  ╠═══╬═══╬═══╬═══╬═══╬═══╬═══╬═══╣\n";
        }
    }
    std::cout << "\n  ╚═══╩═══╩═══╩═══╩═══╩═══╩═══╩═══╝\n";
    std::cout << "    a   b   c   d   e   f   g   h\n\n";
    
    // Display game info
    std::cout << "Turn: " << (whiteTurn ? "White" : "Black") << "\n";
    
    if (enPassantSquare.has_value()) {
        std::cout << "En passant possible at: " 
                  << colToFile(enPassantSquare->second) 
                  << rowToRank(enPassantSquare->first) << "\n";
    }
    
    std::cout << "Castling: ";
    if (whiteKingsideCastle) std::cout << "K";
    if (whiteQueensideCastle) std::cout << "Q";
    if (blackKingsideCastle) std::cout << "k";
    if (blackQueensideCastle) std::cout << "q";
    if (!whiteKingsideCastle && !whiteQueensideCastle && 
        !blackKingsideCastle && !blackQueensideCastle) {
        std::cout << "-";
    }
    std::cout << "\n";
    
    std::cout << "Status: " << getStatusString() << "\n\n";
}

std::string ChessGame::getStatusString() const {
    switch (status) {
        case GameStatus::ACTIVE: return "Active";
        case GameStatus::WHITE_WINS: return "White wins";
        case GameStatus::BLACK_WINS: return "Black wins";
        case GameStatus::DRAW: return "Draw";
        case GameStatus::RESIGNED: return "Resigned";
        default: return "Unknown";
    }
}

bool ChessGame::makeMove(const std::string& algebraicMove) {
    if (status != GameStatus::ACTIVE) {
        std::cout << "Game is not active!\n";
        return false;
    }
    
    std::string coordMove = convertAlgebraicToCoordinate(algebraicMove);
    
    if (coordMove.empty()) {
        std::cout << "Invalid move format: " << algebraicMove << "\n";
        return false;
    }
    
    if (!executeMoveFromCoordinates(coordMove)) {
        return false;
    }
    
    // Check for game end after move
    if (isCheckmate(whiteTurn)) {
        status = whiteTurn ? GameStatus::BLACK_WINS : GameStatus::WHITE_WINS;
        std::cout << "Checkmate! " << getStatusString() << "\n";
    } else if (isStalemate()) {
        status = GameStatus::DRAW;
        std::cout << "Stalemate! Game is a draw.\n";
    } else if (isInCheck(whiteTurn)) {
        std::cout << "Check!\n";
    }
    
    return true;
}

bool ChessGame::executeMoveFromCoordinates(const std::string& coordMove) {
    int fromRow, fromCol, toRow, toCol;
    char promotion = '\0';
    
    if (!parseCoordinateMove(coordMove, fromRow, fromCol, toRow, toCol, promotion)) {
        std::cout << "Invalid coordinate format: " << coordMove << "\n";
        return false;
    }
    
    // Validate move legality
    if (!isMoveLegal(coordMove)) {
        std::cout << "Illegal move: " << coordMove << "\n";
        return false;
    }
    
    Piece movingPiece = board[fromRow][fromCol];
    
    // Clear en passant from previous turn
    std::optional<std::pair<int, int>> oldEnPassant = enPassantSquare;
    enPassantSquare = std::nullopt;
    
    // Handle castling
    if (movingPiece == Piece::WHITE_KING || movingPiece == Piece::BLACK_KING) {
        if (abs(toCol - fromCol) == 2) {
            // Castling move
            board[toRow][toCol] = movingPiece;
            board[fromRow][fromCol] = Piece::EMPTY;
            
            // Move rook
            if (toCol == 6) { // Kingside
                board[toRow][5] = board[toRow][7];
                board[toRow][7] = Piece::EMPTY;
            } else if (toCol == 2) { // Queenside
                board[toRow][3] = board[toRow][0];
                board[toRow][0] = Piece::EMPTY;
            }
            
            updateCastlingRights(fromRow, fromCol);
            whiteTurn = !whiteTurn;
            moveHistory.push_back(coordMove);
            return true;
        }
    }
    
    // Handle en passant capture
    if ((movingPiece == Piece::WHITE_PAWN || movingPiece == Piece::BLACK_PAWN) &&
        oldEnPassant.has_value() && 
        toRow == oldEnPassant->first && toCol == oldEnPassant->second) {
        
        // Remove captured pawn
        int capturedRow = (movingPiece == Piece::WHITE_PAWN) ? toRow - 1 : toRow + 1;
        board[capturedRow][toCol] = Piece::EMPTY;
    }
    
    // Execute move
    board[toRow][toCol] = movingPiece;
    board[fromRow][fromCol] = Piece::EMPTY;
    
    // Handle pawn promotion
    if (promotion != '\0') {
        if (movingPiece == Piece::WHITE_PAWN && toRow == 7) {
            switch (tolower(promotion)) {
                case 'q': board[toRow][toCol] = Piece::WHITE_QUEEN; break;
                case 'r': board[toRow][toCol] = Piece::WHITE_ROOK; break;
                case 'b': board[toRow][toCol] = Piece::WHITE_BISHOP; break;
                case 'n': board[toRow][toCol] = Piece::WHITE_KNIGHT; break;
            }
        } else if (movingPiece == Piece::BLACK_PAWN && toRow == 0) {
            switch (tolower(promotion)) {
                case 'q': board[toRow][toCol] = Piece::BLACK_QUEEN; break;
                case 'r': board[toRow][toCol] = Piece::BLACK_ROOK; break;
                case 'b': board[toRow][toCol] = Piece::BLACK_BISHOP; break;
                case 'n': board[toRow][toCol] = Piece::BLACK_KNIGHT; break;
            }
        }
    }
    
    // Update en passant for double pawn move
    updateEnPassant(fromRow, fromCol, toRow, toCol);
    
    // Update castling rights
    updateCastlingRights(fromRow, fromCol);
    
    // Switch turn
    whiteTurn = !whiteTurn;
    moveHistory.push_back(coordMove);
    
    return true;
}

void ChessGame::updateEnPassant(int fromRow, int fromCol, int toRow, int toCol) {
    Piece piece = board[toRow][toCol];
    
    // Check for double pawn move
    if (piece == Piece::WHITE_PAWN && fromRow == 1 && toRow == 3) {
        enPassantSquare = std::make_pair(2, toCol);
    } else if (piece == Piece::BLACK_PAWN && fromRow == 6 && toRow == 4) {
        enPassantSquare = std::make_pair(5, toCol);
    }
}

void ChessGame::updateCastlingRights(int fromRow, int fromCol) {
    // King moves
    if (fromRow == 0 && fromCol == 4) {
        whiteKingsideCastle = false;
        whiteQueensideCastle = false;
    } else if (fromRow == 7 && fromCol == 4) {
        blackKingsideCastle = false;
        blackQueensideCastle = false;
    }
    
    // Rook moves
    if (fromRow == 0 && fromCol == 0) {
        whiteQueensideCastle = false;
    } else if (fromRow == 0 && fromCol == 7) {
        whiteKingsideCastle = false;
    } else if (fromRow == 7 && fromCol == 0) {
        blackQueensideCastle = false;
    } else if (fromRow == 7 && fromCol == 7) {
        blackKingsideCastle = false;
    }
}

void ChessGame::resign(bool isWhite) {
    if (isWhite) {
        status = GameStatus::BLACK_WINS;
    } else {
        status = GameStatus::WHITE_WINS;
    }
    std::cout << (isWhite ? "White" : "Black") << " resigns. " 
              << getStatusString() << "!\n";
}

void ChessGame::offerDraw() {
    if (drawOffered) {
        std::cout << "Draw offer already pending. Use 'acceptdraw' to accept.\n";
    } else {
        drawOffered = true;
        std::cout << (whiteTurn ? "White" : "Black") << " offers a draw.\n";
        std::cout << "Opponent can use 'acceptdraw' to accept or make a move to decline.\n";
    }
}

bool ChessGame::acceptDraw() {
    if (!drawOffered) {
        std::cout << "No draw offer pending.\n";
        return false;
    }
    
    status = GameStatus::DRAW;
    std::cout << "Draw accepted. Game ends in a draw.\n";
    return true;
}

bool ChessGame::parseCoordinateMove(const std::string& move, int& fromRow, int& fromCol,
                                    int& toRow, int& toCol, char& promotion) {
    if (move.length() < 4) return false;
    
    fromCol = fileToCol(move[0]);
    fromRow = rankToRow(move[1]);
    toCol = fileToCol(move[2]);
    toRow = rankToRow(move[3]);
    
    if (fromCol == -1 || fromRow == -1 || toCol == -1 || toRow == -1) {
        return false;
    }
    
    promotion = '\0';
    if (move.length() == 5) {
        promotion = move[4];
    }
    
    return true;
}

int ChessGame::fileToCol(char file) const {
    if (file >= 'a' && file <= 'h') return file - 'a';
    if (file >= 'A' && file <= 'H') return file - 'A';
    return -1;
}

int ChessGame::rankToRow(char rank) const {
    if (rank >= '1' && rank <= '8') return rank - '1';
    return -1;
}

char ChessGame::colToFile(int col) const {
    if (col >= 0 && col <= 7) return 'a' + col;
    return '?';
}

char ChessGame::rowToRank(int row) const {
    if (row >= 0 && row <= 7) return '1' + row;
    return '?';
}

std::string ChessGame::convertAlgebraicToCoordinate(const std::string& algebraic) {
    std::string move = algebraic;
    
    // Remove check/checkmate symbols
    if (!move.empty() && (move.back() == '+' || move.back() == '#')) {
        move.pop_back();
    }
    
    // Check if already in coordinate notation (e.g., "e2e4" or "e7e8q")
    if (move.length() >= 4 && move.length() <= 5) {
        char fromFile = std::tolower(move[0]);
        char fromRank = move[1];
        char toFile = std::tolower(move[2]);
        char toRank = move[3];
        
        if (fromFile >= 'a' && fromFile <= 'h' &&
            fromRank >= '1' && fromRank <= '8' &&
            toFile >= 'a' && toFile <= 'h' &&
            toRank >= '1' && toRank <= '8') {
            // It's already coordinate notation, return as-is (lowercase)
            std::string result;
            result += fromFile;
            result += fromRank;
            result += toFile;
            result += toRank;
            if (move.length() == 5) {
                result += std::tolower(move[4]);
            }
            return result;
        }
    }
    
    // Handle castling
    if (move == "O-O" || move == "0-0") {
        // Kingside castling
        if (whiteTurn) return "e1g1";
        else return "e8g8";
    } else if (move == "O-O-O" || move == "0-0-0") {
        // Queenside castling
        if (whiteTurn) return "e1c1";
        else return "e8c8";
    }
    
    // Parse piece type
    char pieceChar = '\0';
    size_t idx = 0;
    
    if (isupper(move[0])) {
        pieceChar = move[0];
        idx = 1;
    }
    
    // Parse capture
    bool isCapture = false;
    char sourceFile = '\0';
    char sourceRank = '\0';
    
    // Find destination square (last 2 chars before potential promotion)
    size_t destIdx = move.length() - 2;
    
    // Check for promotion
    char promotion = '\0';
    if (move.length() > 2 && move[move.length() - 2] == '=') {
        promotion = move[move.length() - 1];
        destIdx = move.length() - 4;
    }
    
    if (destIdx < idx || destIdx + 1 >= move.length()) {
        return "";
    }
    
    char destFile = move[destIdx];
    char destRank = move[destIdx + 1];
    
    if (fileToCol(destFile) == -1 || rankToRow(destRank) == -1) {
        return "";
    }
    
    // Parse source hints and capture
    for (size_t i = idx; i < destIdx; i++) {
        if (move[i] == 'x') {
            isCapture = true;
        } else if (move[i] >= 'a' && move[i] <= 'h') {
            sourceFile = move[i];
        } else if (move[i] >= '1' && move[i] <= '8') {
            sourceRank = move[i];
        }
    }
    
    int destRow = rankToRow(destRank);
    int destCol = fileToCol(destFile);
    
    // Find source square
    Piece targetPiece;
    
    if (pieceChar == '\0') {
        // Pawn move
        targetPiece = whiteTurn ? Piece::WHITE_PAWN : Piece::BLACK_PAWN;
        
        // For pawns, if no source file specified but it's a capture, use the file from first char
        if (isCapture && sourceFile == '\0' && idx == 0) {
            sourceFile = move[0];
        }
    } else {
        // Piece move
        Piece foundPiece = findPiece(pieceChar, destRow, destCol, sourceFile, sourceRank, isCapture);
        if (isEmpty(foundPiece)) {
            return "";
        }
        
        // Find the source position
        for (int row = 0; row < 8; row++) {
            for (int col = 0; col < 8; col++) {
                if (board[row][col] == foundPiece) {
                    if (sourceFile != '\0' && fileToCol(sourceFile) != col) continue;
                    if (sourceRank != '\0' && rankToRow(sourceRank) != row) continue;
                    
                    // Simple check: could this piece theoretically reach destination?
                    // (not checking legality, just basic piece movement)
                    bool couldMove = false;
                    
                    if (foundPiece == Piece::WHITE_KNIGHT || foundPiece == Piece::BLACK_KNIGHT) {
                        int dr = abs(row - destRow);
                        int dc = abs(col - destCol);
                        couldMove = (dr == 2 && dc == 1) || (dr == 1 && dc == 2);
                    } else {
                        // For simplicity, assume other pieces can reach if not blocked by obvious rules
                        couldMove = true;
                    }
                    
                    if (couldMove) {
                        std::string result = "";
                        result += colToFile(col);
                        result += rowToRank(row);
                        result += destFile;
                        result += destRank;
                        if (promotion != '\0') {
                            result += tolower(promotion);
                        }
                        return result;
                    }
                }
            }
        }
    }
    
    // Handle pawn moves
    if (pieceChar == '\0') {
        Piece pawn = whiteTurn ? Piece::WHITE_PAWN : Piece::BLACK_PAWN;
        
        for (int row = 0; row < 8; row++) {
            for (int col = 0; col < 8; col++) {
                if (board[row][col] != pawn) continue;
                if (sourceFile != '\0' && fileToCol(sourceFile) != col) continue;
                if (sourceRank != '\0' && rankToRow(sourceRank) != row) continue;
                
                // Check if this pawn could move to destination
                bool couldMove = false;
                
                if (whiteTurn) {
                    // White pawn moves up
                    if (col == destCol && row + 1 == destRow && !isCapture) {
                        couldMove = true;
                    } else if (col == destCol && row == 1 && destRow == 3 && !isCapture) {
                        couldMove = true;
                    } else if (abs(col - destCol) == 1 && row + 1 == destRow && isCapture) {
                        couldMove = true;
                    }
                } else {
                    // Black pawn moves down
                    if (col == destCol && row - 1 == destRow && !isCapture) {
                        couldMove = true;
                    } else if (col == destCol && row == 6 && destRow == 4 && !isCapture) {
                        couldMove = true;
                    } else if (abs(col - destCol) == 1 && row - 1 == destRow && isCapture) {
                        couldMove = true;
                    }
                }
                
                if (couldMove) {
                    std::string result = "";
                    result += colToFile(col);
                    result += rowToRank(row);
                    result += destFile;
                    result += destRank;
                    if (promotion != '\0') {
                        result += tolower(promotion);
                    }
                    return result;
                }
            }
        }
    }
    
    return "";
}

Piece ChessGame::findPiece(char pieceChar, int destRow, int destCol,
                          char sourceFile, char sourceRank, bool isCapture) {
    Piece targetPiece = Piece::EMPTY;
    
    switch (pieceChar) {
        case 'N':
            targetPiece = whiteTurn ? Piece::WHITE_KNIGHT : Piece::BLACK_KNIGHT;
            break;
        case 'B':
            targetPiece = whiteTurn ? Piece::WHITE_BISHOP : Piece::BLACK_BISHOP;
            break;
        case 'R':
            targetPiece = whiteTurn ? Piece::WHITE_ROOK : Piece::BLACK_ROOK;
            break;
        case 'Q':
            targetPiece = whiteTurn ? Piece::WHITE_QUEEN : Piece::BLACK_QUEEN;
            break;
        case 'K':
            targetPiece = whiteTurn ? Piece::WHITE_KING : Piece::BLACK_KING;
            break;
    }
    
    return targetPiece;
}

bool ChessGame::loadFromPGN(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        std::cout << "Failed to open PGN file: " << filename << "\n";
        return false;
    }

    // Reset game state
    initializeBoard();
    whiteTurn = true;
    whiteKingsideCastle = whiteQueensideCastle = true;
    blackKingsideCastle = blackQueensideCastle = true;
    enPassantSquare = std::nullopt;
    status = GameStatus::ACTIVE;
    moveHistory.clear();
    drawOffered = false;

    // Read entire file into a string
    std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    in.close();

    // Extract tag pairs and movetext
    std::istringstream sin(content);
    std::string line;
    std::map<std::string, std::string> tags;
    std::string movetext;

    while (std::getline(sin, line)) {
        // Trim leading spaces
        size_t firstNon = line.find_first_not_of(" \t\r\n");
        if (firstNon == std::string::npos) continue;
        line = line.substr(firstNon);

        if (!line.empty() && line[0] == '[') {
            // Tag line: [Tag "value"]
            size_t tagEnd = line.find(' ', 1);
            size_t valueStart = line.find('"');
            size_t valueEnd = line.rfind('"');
            if (tagEnd != std::string::npos && valueStart != std::string::npos && valueEnd != std::string::npos && valueEnd > valueStart) {
                std::string tag = line.substr(1, tagEnd - 1);
                std::string value = line.substr(valueStart + 1, valueEnd - valueStart - 1);
                tags[tag] = value;
            }
        } else {
            // Accumulate movetext lines
            movetext += line + ' ';
        }
    }

    // Remove comments { ... } and ; rest-of-line comments
    std::string clean = "";
    bool inBrace = false;
    bool inParen = false;
    for (size_t i = 0; i < movetext.size(); ++i) {
        char c = movetext[i];
        if (c == '{') { inBrace = true; continue; }
        if (c == '}') { inBrace = false; continue; }
        if (inBrace) continue;

        if (c == ';') {
            // skip until end of line
            while (i < movetext.size() && movetext[i] != '\n') ++i;
            continue;
        }

        if (c == '(') { inParen = true; continue; }
        if (c == ')') { inParen = false; continue; }
        if (inParen) continue;

        clean.push_back(c);
    }

    // Tokenize by whitespace
    std::istringstream tokens(clean);
    std::string tok;
    std::vector<std::string> moves;
    std::string resultToken = "*";

    while (tokens >> tok) {
        // Remove move numbers like "1." or "1..."
        bool isMoveNumber = false;
        if (!tok.empty() && std::isdigit(tok[0])) {
            // If token ends with '.' it's a move number
            if (tok.find('.') != std::string::npos) {
                isMoveNumber = true;
            }
        }
        if (isMoveNumber) continue;

        // Strip annotation symbols and NAGs (e.g., !, ?, +, #, $n)
        // Keep castling and promotion '=' intact
        std::string cleanTok;
        for (size_t i = 0; i < tok.size(); ++i) {
            if (tok[i] == '!' || tok[i] == '?' ) continue;
            if (tok[i] == '$') break; // skip NAG and everything after in this token
            // keep '+' and '#' because convertAlgebraicToCoordinate strips them
            if (tok[i] == '+' || tok[i] == '#') continue; // they are not needed
            cleanTok.push_back(tok[i]);
        }

        if (cleanTok == "1-0" || cleanTok == "0-1" || cleanTok == "1/2-1/2" || cleanTok == "*") {
            resultToken = cleanTok;
            break; // end of movetext
        }

        // Some tokens may include trailing periods due to bad splits; remove trailing '.'
        while (!cleanTok.empty() && cleanTok.back() == '.') cleanTok.pop_back();
        if (cleanTok.empty()) continue;

        moves.push_back(cleanTok);
    }

    // Replay moves
    for (const auto &m : moves) {
        // Use makeMove which expects SAN or coordinate; it handles both
        if (!makeMove(m)) {
            std::cout << "Failed to apply move from PGN: " << m << "\n";
            return false;
        }
    }

    // Apply result if present
    if (resultToken == "1-0") status = GameStatus::WHITE_WINS;
    else if (resultToken == "0-1") status = GameStatus::BLACK_WINS;
    else if (resultToken == "1/2-1/2") status = GameStatus::DRAW;

    return true;
}

bool ChessGame::saveToPGN(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) {
        std::cout << "Failed to open file for PGN saving: " << filename << "\n";
        return false;
    }

    // Write header tags
    out << "[Event \"Casual Game\"]\n";
    out << "[Site \"Local\"]\n";

    // Date in YYYY.MM.DD
    std::time_t t = std::time(nullptr);
    std::tm tm = *std::localtime(&t);
    out << "[Date \"" << std::setfill('0') << (tm.tm_year + 1900) << "."
        << std::setw(2) << (tm.tm_mon + 1) << "." << std::setw(2) << tm.tm_mday << "\"]\n";

    out << "[Round \"1\"]\n";
    out << "[White \"White\"]\n";
    out << "[Black \"Black\"]\n";

    std::string resultStr = "*";
    if (status == GameStatus::WHITE_WINS) resultStr = "1-0";
    else if (status == GameStatus::BLACK_WINS) resultStr = "0-1";
    else if (status == GameStatus::DRAW) resultStr = "1/2-1/2";

    out << "[Result \"" << resultStr << "\"]\n\n";

    // Write moves from moveHistory in coordinate notation grouped by move numbers
    // moveHistory contains coordinate moves (e.g., e2e4 or e7e8q)
    for (size_t i = 0; i < moveHistory.size(); ++i) {
        if (i % 2 == 0) {
            out << (i/2 + 1) << ". ";
        }
        out << moveHistory[i];
        if (i + 1 < moveHistory.size()) out << " ";
        if (i % 2 == 1) out << "\n";
    }

    if (moveHistory.size() % 2 == 1) out << "\n";

    out << resultStr << "\n";
    out.close();
    return true;
}

// ---- Validation Methods ----

bool ChessGame::isMoveLegal(const std::string& move) const {
    return MoveValidator::isLegalMove(board, move, whiteTurn,
                                      whiteKingsideCastle, whiteQueensideCastle,
                                      blackKingsideCastle, blackQueensideCastle,
                                      enPassantSquare);
}

bool ChessGame::isSquareUnderAttack(int row, int col, bool byWhite) const {
    return MoveValidator::isSquareUnderAttack(board, row, col, byWhite);
}

bool ChessGame::isInCheck(bool isWhite) const {
    return MoveValidator::isKingInCheckOnBoard(board, isWhite);
}

bool ChessGame::isCheckmate(bool isWhite) const {
    // If not in check, can't be checkmate
    if (!isInCheck(isWhite)) {
        return false;
    }
    
    // If in check and no legal moves, it's checkmate
    // Temporarily pretend it's the checked side's turn
    std::vector<std::string> moves = MoveValidator::getAllLegalMoves(
        board, isWhite,
        whiteKingsideCastle, whiteQueensideCastle,
        blackKingsideCastle, blackQueensideCastle,
        enPassantSquare
    );
    
    return moves.empty();
}

bool ChessGame::isStalemate() const {
    // If in check, not stalemate
    if (isInCheck(whiteTurn)) {
        return false;
    }
    
    // If no legal moves and not in check, it's stalemate
    std::vector<std::string> moves = getAllLegalMoves();
    return moves.empty();
}

std::vector<std::string> ChessGame::getAllLegalMoves() const {
    return MoveValidator::getAllLegalMoves(
        board, whiteTurn,
        whiteKingsideCastle, whiteQueensideCastle,
        blackKingsideCastle, blackQueensideCastle,
        enPassantSquare
    );
}

// ---- Bot Integration ----

void ChessGame::enableBot(bool forBlack, int difficulty) {
    botEnabled = true;
    botPlaysBlack = forBlack;
    bot = std::make_unique<ChessBot>(difficulty);
    std::cout << "Bot enabled (playing " << (forBlack ? "Black" : "White") 
              << ", difficulty " << difficulty << ")\n";
}

void ChessGame::disableBot() {
    botEnabled = false;
    bot.reset();
    std::cout << "Bot disabled.\n";
}

std::string ChessGame::getBotMove() {
    if (!bot) {
        return "";
    }
    
    return bot->getBestMove(board, whiteTurn,
                           whiteKingsideCastle, whiteQueensideCastle,
                           blackKingsideCastle, blackQueensideCastle,
                           enPassantSquare);
}

void ChessGame::makeBotMoveIfNeeded() {
    if (!botEnabled || !bot) {
        return;
    }
    
    // Check if it's the bot's turn
    bool isBotTurn = (botPlaysBlack && !whiteTurn) || (!botPlaysBlack && whiteTurn);
    
    if (!isBotTurn) {
        return;
    }
    
    std::string move = getBotMove();
    
    if (move.empty()) {
        // No legal moves - game should be over
        return;
    }
    
    std::cout << "Bot plays: " << move << "\n";
    executeMoveFromCoordinates(move);
    
    // Check for checkmate/stalemate after bot move
    if (isCheckmate(whiteTurn)) {
        status = whiteTurn ? GameStatus::BLACK_WINS : GameStatus::WHITE_WINS;
        std::cout << "Checkmate! " << getStatusString() << "\n";
    } else if (isStalemate()) {
        status = GameStatus::DRAW;
        std::cout << "Stalemate! Game is a draw.\n";
    } else if (isInCheck(whiteTurn)) {
        std::cout << "Check!\n";
    }
}
