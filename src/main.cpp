#include "../include/ChessGame.h"
#include <iostream>
#include <string>
#include <algorithm>

void printHelp() {
    std::cout << "\n=== Console Chess Help ===\n";
    std::cout << "Commands:\n";
    std::cout << "  <move>      - Make a move in algebraic notation (e.g., e4, Nf3, O-O)\n";
    std::cout << "                Or use coordinate notation (e.g., e2e4)\n";
    std::cout << "  resign      - Resign the game\n";
    std::cout << "  draw        - Offer a draw\n";
    std::cout << "  acceptdraw  - Accept a draw offer\n";
    std::cout << "  save <file> - Save game to PGN (not implemented)\n";
    std::cout << "  load <file> - Load game from PGN (not implemented)\n";
    std::cout << "  help        - Show this help message\n";
    std::cout << "  quit        - Exit the game\n";
    std::cout << "\nMove notation examples:\n";
    std::cout << "  e4          - Pawn to e4\n";
    std::cout << "  Nf3         - Knight to f3\n";
    std::cout << "  Bxe5        - Bishop captures on e5\n";
    std::cout << "  O-O         - Kingside castling\n";
    std::cout << "  O-O-O       - Queenside castling\n";
    std::cout << "  e8=Q        - Pawn promotes to Queen\n";
    std::cout << "  Nbd7        - Knight from b-file to d7 (disambiguation)\n";
    std::cout << "  e2e4        - Coordinate notation (alternative)\n";
    std::cout << "==========================\n\n";
}

void printWelcome() {
    std::cout << "\n";
    std::cout << "╔═══════════════════════════════════════╗\n";
    std::cout << "║       CONSOLE CHESS GAME              ║\n";
    std::cout << "║                                       ║\n";
    std::cout << "║  Type 'help' for commands             ║\n";
    std::cout << "║  Type 'quit' to exit                  ║\n";
    std::cout << "╚═══════════════════════════════════════╝\n";
    std::cout << "\n";
}

std::string toLower(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

int main() {
    ChessGame game;
    
    printWelcome();
    game.displayBoard();
    
    std::string input;
    
    while (game.getStatus() == GameStatus::ACTIVE) {
        std::cout << (game.isWhiteTurn() ? "White" : "Black") << " > ";
        std::getline(std::cin, input);
        
        // Trim whitespace
        input.erase(0, input.find_first_not_of(" \t\n\r"));
        input.erase(input.find_last_not_of(" \t\n\r") + 1);
        
        if (input.empty()) {
            continue;
        }
        
        std::string command = input;
        std::string arg;
        
        // Split command and argument
        size_t spacePos = input.find(' ');
        if (spacePos != std::string::npos) {
            command = input.substr(0, spacePos);
            arg = input.substr(spacePos + 1);
        }
        
        std::string lowerCmd = toLower(command);
        
        if (lowerCmd == "quit" || lowerCmd == "exit" || lowerCmd == "q") {
            std::cout << "Thanks for playing!\n";
            break;
        } else if (lowerCmd == "help" || lowerCmd == "h" || lowerCmd == "?") {
            printHelp();
        } else if (lowerCmd == "resign") {
            game.resign(game.isWhiteTurn());
            game.displayBoard();
        } else if (lowerCmd == "draw") {
            game.offerDraw();
        } else if (lowerCmd == "acceptdraw") {
            if (game.acceptDraw()) {
                game.displayBoard();
            }
        } else if (lowerCmd == "save") {
            if (arg.empty()) {
                std::cout << "Usage: save <filename>\n";
            } else {
                game.saveToPGN(arg);
            }
        } else if (lowerCmd == "load") {
            if (arg.empty()) {
                std::cout << "Usage: load <filename>\n";
            } else {
                if (game.loadFromPGN(arg)) {
                    game.displayBoard();
                }
            }
        } else if (lowerCmd == "display" || lowerCmd == "show" || lowerCmd == "board") {
            game.displayBoard();
        } else {
            // Try to make a move
            if (game.makeMove(input)) {
                game.displayBoard();
            } else {
                std::cout << "Invalid move. Type 'help' for assistance.\n";
            }
        }
    }
    
    // Game ended
    if (game.getStatus() != GameStatus::ACTIVE) {
        std::cout << "\n=== GAME OVER ===\n";
        std::cout << "Result: " << game.getStatusString() << "\n";
        std::cout << "==================\n\n";
    }
    
    return 0;
}
