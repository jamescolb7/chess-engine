#include "board.h"
#include <stdio.h>

const char *player_string(enum chess_player player)
{
    switch (player)
    {
    case PLAYER_WHITE:
        return "white";
    case PLAYER_BLACK:
        return "black";
    }
}

const char *piece_string(enum chess_piece piece)
{
    switch (piece)
    {
    case EMPTY_SPOT:
        return "empty";
    case PIECE_PAWN:
        return "pawn";
    case PIECE_KNIGHT:
        return "knight";
    case PIECE_BISHOP:
        return "bishop";
    case PIECE_ROOK:
        return "rook";
    case PIECE_QUEEN:
        return "queen";
    case PIECE_KING:
        return "king";
    }
}

void board_initialize(struct chess_board *board)
{
    board->next_move_player = PLAYER_WHITE;
    // TODO: initialize the board state for a new chess game.
    for (int rank = 0; rank < 8; rank++)
    {
        for (int file = 0; file < 8; file++)
        {
            // Generate the coordinate
            struct board_coordinate coordinate = {
                rank + 1,
                file + 1
            };

            enum chess_piece piece_type = EMPTY_SPOT;
            enum chess_player piece_color = (rank > 1 && rank < 6) ? PLAYER_NONE : rank > 4 ? PLAYER_BLACK : PLAYER_WHITE;

            if (rank == 0 || rank == 7) {
                //In the first or last ranks of the board, add rooks, knights, bishops, queen, king
                if (file == 0 || file == 7) {
                    piece_type = PIECE_ROOK;
                } else if (file == 1 || file == 6) {
                    piece_type = PIECE_KNIGHT;
                } else if (file == 2 || file == 5) {
                    piece_type = PIECE_BISHOP;
                } else if (file == 3) {
                    piece_type = PIECE_QUEEN;
                } else if (file == 4) {
                    piece_type = PIECE_KING;
                }
            } else if (rank == 1 || rank == 6) {
                //In the second to first/last ranks of the board, add in the pawns
                piece_type = PIECE_PAWN;
            }

            //Update the board with the coordinate and piece
            struct board_spot spot = {
                piece_type,
                piece_color,
                coordinate
            };

            board->data[rank][file] = spot;
        }
    }
}

void board_complete_move(const struct chess_board *board, struct chess_move *move)
{
    // TODO: complete the move.
}

void board_apply_move(struct chess_board *board, const struct chess_move *move)
{
    // TODO: apply a completed move to the board.

    // The final step is to update the the turn of players in the board state.
    switch (board->next_move_player)
    {
    case PLAYER_WHITE:
        board->next_move_player = PLAYER_BLACK;
        break;
    case PLAYER_BLACK:
        board->next_move_player = PLAYER_WHITE;
        break;
    }
}

void board_summarize(const struct chess_board *board)
{
    // TODO: print the state of the game.
}
