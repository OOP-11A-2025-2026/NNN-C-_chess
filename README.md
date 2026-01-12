# Console Chess Game

A C++ console-based chess game with algebraic notation support.

## Features

- **Complete Board State Management**: 8x8 array representation with piece enums
- **Algebraic Notation Input**: Standard chess notation (e4, Nf3, O-O, etc.)
- **Coordinate Notation Support**: Alternative format (e2e4, g1f3, etc.)
- **Special Moves**:
  - Castling (kingside and queenside)
  - En passant captures
  - Pawn promotion
- **Game Flow**: Resign and draw offer/accept functionality
- **State Tracking**: Castling rights, en passant squares, move history

## Not Implemented (Stubbed)

- Move validation (all moves are accepted without checking legality)
- Check/checkmate detection
- Stalemate detection
- PGN file loading and saving

## Building

```bash
make
```

## Running

```bash
make run
# or
./bin/chess
```

## Usage

### Commands

- `<move>` - Make a move in algebraic or coordinate notation
- `resign` - Resign the current game
- `draw` - Offer a draw to opponent
- `acceptdraw` - Accept a pending draw offer
- `help` - Show help message
- `quit` - Exit the game

### Move Notation Examples

**Algebraic Notation:**
- `e4` - Pawn to e4
- `Nf3` - Knight to f3
- `Bxe5` - Bishop captures on e5
- `O-O` - Kingside castling
- `O-O-O` - Queenside castling
- `e8=Q` - Pawn promotes to Queen
- `Nbd7` - Knight from b-file to d7 (disambiguation)

**Coordinate Notation:**
- `e2e4` - Move from e2 to e4
- `g1f3` - Move from g1 to f3
- `e7e8q` - Move from e7 to e8 and promote to queen

## Project Structure

```
.
├── include/
│   ├── Piece.h         # Piece and GameStatus enums
│   └── ChessGame.h     # Main game class declaration
├── src/
│   ├── ChessGame.cpp   # Game logic implementation
│   └── main.cpp        # Entry point and console interface
├── Makefile            # Build configuration
└── IMPLEMENTATION_PLAN.md  # Detailed implementation plan
```

## Implementation Details

### State Storage

- **Board**: `Piece board[8][8]` - 2D array of piece enums
- **Castling Rights**: Four boolean flags (white/black, kingside/queenside)
- **En Passant**: Optional coordinate pair, cleared each turn unless used
- **Turn Tracking**: Boolean for white/black turn
- **Move History**: Vector of move strings

### Design Decisions

- Row 0 represents rank 1 (white's back rank)
- Files a-h map to columns 0-7
- Ranks 1-8 map to rows 0-7
- Internal move format uses coordinate notation for simplicity
- Algebraic notation is converted to coordinates before execution
- No move validation allows playing any moves (useful for testing/analysis)

## Future Enhancements

These features are planned but not yet implemented:

- Full move validation with legal move generation
- Check, checkmate, and stalemate detection
- Complete PGN file format support
- Move history with undo/redo
- Time controls
- AI opponent with position evaluation

## Clean Build

```bash
make clean
make
```

## License

MIT
