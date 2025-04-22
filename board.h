#ifndef BOARD_H



#define BOARD_H

typedef enum {
    EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING
} PieceType;

typedef enum {
    NONE, WHITE, BLACK
} PieceColor;

typedef struct {
    PieceType type;
    PieceColor color;
    int is_empty;
} Piece;

typedef struct {
    int row;
    int col;
} Position;

extern Piece board[8][8];

void init_board();

void print_board(int player);

void move_piece(Position from, Position to);

Piece get_piece(Position pos);

char get_piece_char(Piece piece);

#define SYMBOLS \
    const char S_NONE = '.'; \
    const char S_PAWN = 'P'; \
    const char S_ROOK = 'R'; \
    const char S_KNIGHT = 'N'; \
    const char S_BISHOP = 'B'; \
    const char S_QUEEN = 'Q'; \
    const char S_KING = 'K';



#endif
