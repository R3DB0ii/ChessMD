#include "board.h"
#include "logic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    init_board();

    Position from, to;
    char input[10];
    int turn = 0; // 0: white, 1: black

    Piece temp_board[8][8];

    while (1) {

        PieceColor current_player = (turn % 2 == 0) ? WHITE : BLACK;

	print_board(current_player);

        printf("\nTurno del giocatore %s\n", current_player == WHITE ? "BIANCO" : "NERO");

        if (!has_legal_moves(board, current_player)) {
            if (is_in_check(board, current_player)) {
                printf("Checkmate! %s wins!\n", current_player == WHITE ? "Black" : "White");
            } else {
                printf("Stalemate! It's a draw.\n");
            }
            break;
        }

        // Leggi l'input in formato tipo "e2 e4"
        printf("Inserisci la mossa (es. e2 e4): ");
        if (!fgets(input, sizeof(input), stdin)) {
            fprintf(stderr, "Errore nella lettura dell'input.\n");
            continue;
        }

        // Controllo di validità minima dell'input
        if (strlen(input) < 5 || input[2] != ' ') {
            printf("Formato input non valido. Usa il formato 'e2 e4'.\n");
            continue;
        }

        // Parsing notazione algebrica
        from.col = input[0] - 'a';
        from.row = 8 - (input[1] - '0');
        to.col   = input[3] - 'a';
        to.row   = 8 - (input[4] - '0');

        // Controlla che le coordinate siano nella scacchiera
        if (from.row < 0 || from.row > 7 || from.col < 0 || from.col > 7 ||
            to.row < 0 || to.row > 7 || to.col < 0 || to.col > 7) {
            printf("Coordinate fuori dai limiti.\n");
            continue;
        }

        // Controllo sul possesso del pezzo
        Piece moving_piece = board[from.row][from.col];
        if (moving_piece.type == NONE) {
            printf("Non c'è nessun pezzo nella casella di partenza.\n");
            continue;
        }
        if (moving_piece.color != current_player) {
            printf("Non puoi muovere un pezzo dell'avversario!\n");
            continue;
        }

        // Controllo validità mossa
        if (!is_valid_move(board, from, to)) {
            printf("Mossa non valida secondo la logica di gioco.\n");
            continue;
        }

	if (is_in_check(board, current_player)) {
	    memcpy(temp_board, board, sizeof(Piece) * 64);
	    temp_board[to.row][to.col] = temp_board[from.row][from.col];
	    temp_board[from.row][from.col] = (Piece){NONE, WHITE};
	    if (is_in_check(temp_board, current_player)) {
		printf("You are in CHECK!\n");
		continue;
	    }
	}

        // Esecuzione della mossa
        board[to.row][to.col] = board[from.row][from.col];
        board[from.row][from.col] = (Piece){NONE, WHITE}; // Bianco come default neutro

        turn++; // Passa al prossimo turno
    }

    return 0;
}
