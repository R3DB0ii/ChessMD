#include <stdio.h>
#include "board.h"
#include <ctype.h>
#include <string.h>

Piece board[8][8];

void init_board() {
    // Azzeramento
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            board[r][c] = (Piece){.type=NONE, .is_empty=1};

    PieceType lineup[8] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};

    // Neri
    for (int c = 0; c < 8; c++) {
        board[0][c] = (Piece){.type=lineup[c], .color=BLACK, .is_empty=0};
        board[1][c] = (Piece){.type=PAWN, .color=BLACK, .is_empty=0};
    }

    // Bianchi
    for (int c = 0; c < 8; c++) {
        board[7][c] = (Piece){.type=lineup[c], .color=WHITE, .is_empty=0};
        board[6][c] = (Piece){.type=PAWN, .color=WHITE, .is_empty=0};
    }
}

char get_piece_char(Piece p) {
    SYMBOLS
    if (p.is_empty) return S_NONE;

    char symbol;
    switch (p.type) {
        case PAWN:   symbol = S_PAWN; break;
        case ROOK:   symbol = S_ROOK; break;
        case KNIGHT: symbol = S_KNIGHT; break;
        case BISHOP: symbol = S_BISHOP; break;
        case QUEEN:  symbol = S_QUEEN; break;
        case KING:   symbol = S_KING; break;
        default:     symbol = S_NONE;
    }
    return (p.color == WHITE) ? symbol : tolower(symbol);
}

void print_board(int player) {
    int row_start = (player == WHITE) ? 0 : 7;
    int row_end = (player == WHITE) ? 8 : -1;
    int row_step = (player == WHITE) ? 1 : -1;

    int col_start = (player == WHITE) ? 0 : 7;
    int col_end = (player == WHITE) ? 8 : -1;
    int col_step = (player == WHITE) ? 1 : -1;

    // Intestazione delle colonne
    printf("\n  ");
    for (int c = col_start; c != col_end; c += col_step) {
        printf("%c ", 'a' + c);
    }
    printf("\n");

    // Corpo della scacchiera
    int row_label = (player == WHITE) ? 8 : 1;
    int row_label_step = (player == WHITE) ? -1 : 1;

    // Stampa righe con numeri corretti
    for (int r = row_start; r != row_end; r += row_step, row_label += row_label_step) {
        printf("%d ", row_label);
        for (int c = col_start; c != col_end; c += col_step) {
            printf("%c ", get_piece_char(board[r][c]));
        }
        printf("\n");
    }
}

void move_piece(Position from, Position to) {
    if (board[from.row][from.col].is_empty) {
        printf("Nessun pezzo in posizione iniziale.\n");
        return;
    }
    board[to.row][to.col] = board[from.row][from.col];
    board[from.row][from.col] = (Piece){.type=NONE, .is_empty=1};
}

Position parse_position(const char *input) {
    Position p = {-1, -1};
    if (strlen(input) != 2) return p;

    char file = tolower(input[0]);
    char rank = input[1];

    if (file < 'a' || file > 'h') return p;
    if (rank < '1' || rank > '8') return p;

    p.col = file - 'a';
    p.row = 8 - (rank - '0');
    return p;
}
