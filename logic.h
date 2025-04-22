#ifndef LOGIC_H
#define LOGIC_H

#include "board.h"
#include <stdbool.h>

// Funzioni per verificare se una mossa è valida
bool is_valid_move(Piece board[8][8], Position from, Position to);
bool is_in_check(Piece board[8][8], PieceColor color);
bool has_legal_moves(Piece board[8][8], PieceColor color);

// Altre funzioni per gestire la logica di gioco, se necessario
// Ad esempio: controllo scacco, scacco matto, arrocco, ecc.

#endif
