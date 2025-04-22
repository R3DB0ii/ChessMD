#include "board.h"
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

bool is_valid_pawn_move(Piece board[8][8], Position from, Position to) {
    int direction = (board[from.row][from.col].color == WHITE) ? -1 : 1;
    int start_row = (board[from.row][from.col].color == WHITE) ? 6 : 1;

    // Movimento normale (1 casella avanti)
    if (from.col == to.col && to.row == from.row + direction && board[to.row][to.col].type == NONE)
        return true;

    // Movimento doppio (solo per il primo movimento)
    if (from.row == start_row && to.row == from.row + 2*direction && from.col == to.col &&
        board[to.row][to.col].type == NONE)
        return true;

    // Cattura diagonale
    if (abs(to.col - from.col) == 1 && to.row == from.row + direction && 
        board[to.row][to.col].type != NONE && 
        board[to.row][to.col].color != board[from.row][from.col].color)
        return true;

    return false;
}

bool is_valid_rook_move(Piece board[8][8], Position from, Position to) {
    if (from.row != to.row && from.col != to.col) return false; // Movimento orizzontale o verticale

    int row_step = (to.row > from.row) ? 1 : (to.row < from.row) ? -1 : 0;
    int col_step = (to.col > from.col) ? 1 : (to.col < from.col) ? -1 : 0;

    // Controlla se ci sono pezzi tra la posizione di partenza e quella di destinazione
    int r = from.row + row_step, c = from.col + col_step;
    while (r != to.row || c != to.col) {
        if (board[r][c].type != NONE) return false;
        r += row_step;
        c += col_step;
    }

    return true;
}

bool is_valid_knight_move(Piece board[8][8], Position from, Position to) {
    int row_diff = abs(to.row - from.row);
    int col_diff = abs(to.col - from.col);

    // Il cavallo si muove a forma di "L" (due caselle in una direzione, una nell'altra)
    if ((row_diff == 2 && col_diff == 1) || (row_diff == 1 && col_diff == 2)) {
        return true;
    }

    return false;
}

bool is_valid_bishop_move(Piece board[8][8], Position from, Position to) {
    if (abs(to.row - from.row) != abs(to.col - from.col)) return false; // Movimento diagonale

    int row_step = (to.row > from.row) ? 1 : (to.row < from.row) ? -1 : 0;
    int col_step = (to.col > from.col) ? 1 : (to.col < from.col) ? -1 : 0;

    // Controlla se ci sono pezzi tra la posizione di partenza e quella di destinazione
    int r = from.row + row_step, c = from.col + col_step;
    while (r != to.row || c != to.col) {
        if (board[r][c].type != NONE) return false;
        r += row_step;
        c += col_step;
    }

    return true;
}

bool is_valid_queen_move(Piece board[8][8], Position from, Position to) {
    // La regina si muove come una torre o come un alfiere
    if (is_valid_rook_move(board, from, to)) return true;
    if (is_valid_bishop_move(board, from, to)) return true;
    return false;
}

bool is_valid_king_move(Piece board[8][8], Position from, Position to) {
    int row_diff = abs(to.row - from.row);
    int col_diff = abs(to.col - from.col);

    // Il re si muove di una casella in qualsiasi direzione
    if (row_diff <= 1 && col_diff <= 1) {
        return true;
    }

    return false;
}



bool is_valid_move(Piece board[8][8], Position from, Position to) {
    Piece piece = board[from.row][from.col];

    if (piece.type == NONE) return false;  // Nessun pezzo sulla casella iniziale

    if (to.row < 0 || to.row >= 8 || to.col < 0 || to.col >= 8)
        return false;  // Movimento fuori dalla scacchiera

    if (board[to.row][to.col].type != NONE &&
        board[to.row][to.col].color == piece.color)
        return false;  // Destinazione occupata da un pezzo dello stesso colore

    switch (piece.type) {
        case PAWN:   return is_valid_pawn_move(board, from, to);
        case ROOK:   return is_valid_rook_move(board, from, to);
        case KNIGHT: return is_valid_knight_move(board, from, to);
        case BISHOP: return is_valid_bishop_move(board, from, to);
        case QUEEN:  return is_valid_queen_move(board, from, to);
        case KING:   return is_valid_king_move(board, from, to);
        default: return false;
    }
}

bool is_in_check(Piece board[8][8], PieceColor color) {
    Position king_pos = {-1, -1};

    // Trova la posizione del re
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (board[r][c].type == KING && board[r][c].color == color) {
                king_pos.row = r;
                king_pos.col = c;
                break;
            }
        }
    }

    // Cerca se qualche pezzo avversario può attaccare il re
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (board[r][c].color != color && board[r][c].type != NONE) {
                Position from = {r, c};
                if (is_valid_move(board, from, king_pos)) {
                    return true;
                }
            }
        }
    }

    return false;
}

bool has_legal_moves(Piece board[8][8], PieceColor color) {
    Piece temp_board[8][8];
    memcpy(temp_board, board, sizeof(Piece) * 64);

    for (int r1 = 0; r1 < 8; r1++) {
        for (int c1 = 0; c1 < 8; c1++) {
            if (temp_board[r1][c1].color == color) {
                Position from = {r1, c1};
                for (int r2 = 0; r2 < 8; r2++) {
                    for (int c2 = 0; c2 < 8; c2++) {
                        Position to = {r2, c2};
                        if (is_valid_move(temp_board, from, to)) {
                            // Simula la mossa
                            Piece backup_from = temp_board[from.row][from.col];
                            Piece backup_to = temp_board[to.row][to.col];

                            temp_board[to.row][to.col] = temp_board[from.row][from.col];
                            temp_board[from.row][from.col] = (Piece){NONE, WHITE};

                            if (!is_in_check(temp_board, color)) {
                                return true;
                            }

                            // Ripristina
                            temp_board[from.row][from.col] = backup_from;
                            temp_board[to.row][to.col] = backup_to;
                        }
                    }
                }
            }
        }
    }

    return false;
}
