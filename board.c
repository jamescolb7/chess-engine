#include "board.h"
#include <stdio.h>
#include "panic.h"

// Method to print out an example of the board's state for testing
void board_print(const struct chess_board *board)
{
    for (int rank = 0; rank < 9; rank++)
    {
        for (int file = 0; file < 8; file++)
        {
            if (rank == 8)
            {
                // Print off letters on the bottom
                if (file == 0)
                {
                    printf("-  ");
                }
                printf("%c  ", number_letter(file));
            }
            else
            {
                // Print the numbers on the side
                if (file == 0)
                {
                    printf("%d ", 8 - rank);
                }
                struct board_spot spot = board->data[7 - rank][file];

                char value;

                switch (spot.piece_type)
                {
                case PIECE_PAWN:
                    value = 'P';
                    break;
                case PIECE_ROOK:
                    value = 'R';
                    break;
                case PIECE_KNIGHT:
                    value = 'N';
                    break;
                case PIECE_BISHOP:
                    value = 'B';
                    break;
                case PIECE_KING:
                    value = 'K';
                    break;
                case PIECE_QUEEN:
                    value = 'Q';
                    break;
                default:
                    value = '-';
                    break;
                }

                printf(" %c", value, spot.piece_color == PLAYER_WHITE ? "W" : "B");
                if (spot.black_threatened)
                    printf("BT ");
                if (spot.white_threatened)
                    printf("WT ");
                if (!spot.black_threatened && !spot.white_threatened)
                    printf("   ");

                if (file == 7)
                    printf("\n");
            }
        }
    }

    printf("\n \n");
}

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

// Functions that convert numbers to letters, or the opposite
// ex. (1 is a, 2 is b, etc)
const char number_letter(int number)
{
    return number + 'a';
}

const int letter_number(char letter)
{
    return letter - 'a';
}

// Convert piece characters to enumerated types
const enum chess_piece char_piece(char piece)
{
    switch (piece)
    {
    case 'P':
        return PIECE_PAWN;
        break;
    case 'N':
        return PIECE_KNIGHT;
        break;
    case 'B':
        return PIECE_BISHOP;
        break;
    case 'R':
        return PIECE_ROOK;
        break;
    case 'Q':
        return PIECE_QUEEN;
        break;
    case 'K':
        return PIECE_KING;
        break;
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
                file + 1,
                -1};

            enum chess_piece piece_type = EMPTY_SPOT;
            enum chess_player piece_color = (rank > 1 && rank < 6) ? PLAYER_NONE : rank > 4 ? PLAYER_BLACK
                                                                                            : PLAYER_WHITE;

            if (rank == 0 || rank == 7)
            {
                // In the first or last ranks of the board, add rooks, knights, bishops, queen, king
                if (file == 0 || file == 7)
                {
                    piece_type = PIECE_ROOK;
                }
                else if (file == 1 || file == 6)
                {
                    piece_type = PIECE_KNIGHT;
                }
                else if (file == 2 || file == 5)
                {
                    piece_type = PIECE_BISHOP;
                }
                else if (file == 3)
                {
                    piece_type = PIECE_QUEEN;
                }
                else if (file == 4)
                {
                    piece_type = PIECE_KING;
                }
            }
            else if (rank == 1 || rank == 6)
            {
                // In the second to first/last ranks of the board, add in the pawns
                piece_type = PIECE_PAWN;
            }

            // if (rank == 3 && file == 3)
            // {
            //     piece_color = PLAYER_WHITE;
            //     piece_type = PIECE_BISHOP;
            // }

            // if (rank == 6 && file == 1)
            // {
            //     piece_color = PLAYER_BLACK;
            //     piece_type = PIECE_ROOK;
            // }

            // if (rank == 1 && file == 1)
            // {
            //     piece_color = PLAYER_WHITE;
            //     piece_type = PIECE_KNIGHT;
            // }

            // if (rank == 1 && file == 3)
            // {
            //     piece_color = PLAYER_WHITE;
            //     piece_type = PIECE_PAWN;
            // }

            // if (rank == 0 && file == 4)
            // {
            //     piece_color = PLAYER_WHITE;
            //     piece_type = PIECE_BISHOP;
            // }

            // if (rank == 6 && file == 4)
            // {
            //     piece_color = PLAYER_BLACK;
            //     piece_type = PIECE_PAWN;
            // }

            // if (rank == 7 && file == 4)
            // {
            //     piece_color = PLAYER_BLACK;
            //     piece_type = PIECE_QUEEN;
            // }

            // Update the board with the coordinate and piece
            struct board_spot spot = {
                piece_type,
                piece_color,
                coordinate,
                PLAYER_NONE};

            board->data[rank][file] = spot;

            // Add struct for blank capabilities
            struct piece_capabilities capabilities =
                {
                    false,
                    false};

            board->data[rank][file].capabilities = capabilities;
        }
    }
}

// Check if a spot on the board has a piece that is of the opposite color
bool has_piece(struct chess_board *board, int rank, int file, enum chess_player color)
{
    if (rank < 0 || rank > 7 || file < 0 || file > 7)
        return false;

    // Prevent the threat from going through any pieces, unless it is an enemy king
    struct board_spot spot = board->data[rank][file];
    if (spot.piece_type == EMPTY_SPOT || (spot.piece_type == PIECE_KING && spot.piece_color != color))
    {
        return false;
    }
    else
    {
        return true;
    }
}

void update_threat(struct chess_board *board, int rank, int file, enum chess_player color)
{
    //|| board->data[rank][file].piece_color == color
    if (rank < 0 || rank > 7 || file < 0 || file > 7)
        return;

    if (color == PLAYER_BLACK)
    {
        board->data[rank][file].black_threatened = true;
    }
    else if (color == PLAYER_WHITE)
    {
        board->data[rank][file].white_threatened = true;
    }
}

void threat_hv(struct chess_board *board, int rank, int file, enum chess_player color)
{
    // Update ranks

    // Above the piece
    for (int i = 0; i < 7 - rank; i++)
    {
        update_threat(board, rank + i + 1, file, color);
        if (has_piece(board, rank + i + 1, file, color))
            break;
    }

    // Below the piece

    for (int i = 0; i < rank; i++)
    {
        update_threat(board, rank - i - 1, file, color);
        if (has_piece(board, rank - i - 1, file, color))
            break;
    }

    // Update files

    // Left side
    for (int i = 0; i < file; i++)
    {
        update_threat(board, rank, file - i - 1, color);
        if (has_piece(board, rank, file - i - 1, color))
            break;
    }

    // Right side
    for (int i = 0; i < 7 - file; i++)
    {
        update_threat(board, rank, file + i + 1, color);
        if (has_piece(board, rank, file + i + 1, color))
            break;
    }
}

void threat_diagonal(struct chess_board *board, int rank, int file, enum chess_player color)
{
    // Right side diagonals
    // take this to be the x axis, adding the values to the rank/file

    // Top right
    for (int i = 0; i < 8 - file; i++)
    {
        update_threat(board, rank + i + 1, file + i + 1, color);
        if (has_piece(board, rank + i + 1, file + i + 1, color))
            break;
    }

    // Bottom right
    for (int i = 0; i < 8 - file; i++)
    {
        update_threat(board, rank - i - 1, file + i + 1, color);
        if (has_piece(board, rank - i - 1, file + i + 1, color))
            break;
    }

    // Left side diagonals
    // Top left
    for (int i = 0; i < file; i++)
    {
        update_threat(board, rank + i + 1, file - i - 1, color);
        if (has_piece(board, rank + i + 1, file - i - 1, color))
            break;
    }

    // Bottom left
    for (int i = 0; i < file; i++)
    {
        update_threat(board, rank - i - 1, file - i - 1, color);
        if (has_piece(board, rank - i - 1, file - i - 1, color))
            break;
    }
}

// Mark on the board which cells are under either threats by black/white pieces
void update_threat_range(struct chess_board *board)
{
    // Clear the existing threats in the board for the new move
    for (int rank = 0; rank < 8; rank++)
    {
        for (int file = 0; file < 8; file++)
        {
            board->data[rank][file].black_threatened = false;
            board->data[rank][file].white_threatened = false;
        }
    }

    for (int rank = 0; rank < 8; rank++)
    {
        for (int file = 0; file < 8; file++)
        {
            struct board_spot spot = board->data[rank][file];
            enum chess_piece piece_type = spot.piece_type;
            enum chess_player piece_color = spot.piece_color;

            switch (piece_type)
            {
            case PIECE_PAWN:
                // break;
                // Checking diagonally, either in the direction up or down, depending if it is white or black (1 cell vertical)
                int rank_index = rank + (spot.piece_color == PLAYER_WHITE ? 1 : -1);
                if (!has_piece(board, rank_index, file + 1, piece_color))
                    update_threat(board, rank_index, file + 1, piece_color);
                if (!has_piece(board, rank_index, file - 1, piece_color))
                    update_threat(board, rank_index, file - 1, piece_color);

                break;
            case PIECE_BISHOP:
                // break;
                threat_diagonal(board, rank, file, piece_color);
                break;
            case PIECE_ROOK:
                // break;
                threat_hv(board, rank, file, piece_color);
                break;
            case PIECE_QUEEN:
                // break;
                threat_hv(board, rank, file, piece_color);
                threat_diagonal(board, rank, file, piece_color);
                break;
            case PIECE_KING:
                // break;
                for (int i = 0; i < 3; i++)
                {
                    if (!has_piece(board, rank + 1, file - 1 + i, piece_color))
                        update_threat(board, rank + 1, file - 1 + i, piece_color);
                    if (!has_piece(board, rank - 1, file - 1 + i, piece_color))
                        update_threat(board, rank - 1, file - 1 + i, piece_color);
                }
                if (!has_piece(board, rank, file - 1, piece_color))
                    update_threat(board, rank, file - 1, piece_color);
                if (!has_piece(board, rank, file + 1, piece_color))
                    update_threat(board, rank, file + 1, piece_color);

                break;
            case PIECE_KNIGHT:
                // Above knight
                int up_occ[2] = {0, 0};

                for (int i = 0; i < 2; i++)
                {
                    if (has_piece(board, rank + i + 1, file, piece_color))
                    {
                        up_occ[i] = 1;
                    }
                }

                // The first above knight
                if (!up_occ[0])
                {
                    // Left/right sides
                    update_threat(board, rank + 1, file + 2, piece_color);
                    update_threat(board, rank + 1, file - 2, piece_color);

                    // Second above knight
                    if (!up_occ[1])
                    {
                        update_threat(board, rank + 2, file + 1, piece_color);
                        update_threat(board, rank + 2, file - 1, piece_color);
                    }
                }

                // Below knight
                int down_occ[2] = {0, 0};

                for (int i = 0; i < 2; i++)
                {
                    if (has_piece(board, rank - i - 1, file, piece_color))
                    {
                        down_occ[i] = 1;
                    }
                }

                // The first below knight
                if (!down_occ[0])
                {
                    // Left/right sides
                    update_threat(board, rank - 1, file + 2, piece_color);
                    update_threat(board, rank - 1, file - 2, piece_color);

                    // Second below knight
                    if (!down_occ[1])
                    {
                        update_threat(board, rank - 2, file + 1, piece_color);
                        update_threat(board, rank - 2, file - 1, piece_color);
                    }
                }
            }
        }
    }
}

// Returns the number of pieces of a specific type (Specified in move) that can move to a specific point. If the value is 2 it would prompt an error on an unambiguous move, or an ambiguous knight move
int find_piece(struct chess_move *move, struct chess_board *board)
{
    int total_pieces = 0;
    switch (move->piece_type)
    {
    // Check all pieces diagonally from the end square
    case PIECE_BISHOP:
        // RIGHT_UP CHECK (Increase Rank and File)
        for (int i = 1; i < (8 - move->end_coordinate.file) && i < (8 - move->end_coordinate.rank); i++)
        {
            // Checks every tile in the up right direction. If it has a bishop of the same colour on that tile, then it passes true.
            if (board->data[move->end_coordinate.rank + i][move->end_coordinate.file + i].piece_type == PIECE_BISHOP && board->data[move->end_coordinate.rank + i][move->end_coordinate.file + i].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank + i;
                    move->start_coordinate.file = move->end_coordinate.file + i;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file + i == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank + i;
                        move->start_coordinate.file = move->end_coordinate.file + i;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank + i][move->end_coordinate.file + i].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        // RIGHT_DOWN CHECK (Decrese Rank, Increase File)
        for (int i = 1; i < (8 - move->end_coordinate.file) && i < move->end_coordinate.rank + 1; i++)
        {
            // Checks every tile in the up right direction. If it has a bishop of the same colour on that tile, then it passes true.
            if (board->data[move->end_coordinate.rank - i][move->end_coordinate.file + i].piece_type == PIECE_BISHOP && board->data[move->end_coordinate.rank - i][move->end_coordinate.file + i].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank - i;
                    move->start_coordinate.file = move->end_coordinate.file + i;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file + i == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank - i;
                        move->start_coordinate.file = move->end_coordinate.file + i;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank - i][move->end_coordinate.file + i].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        // LEFT_UP CHECK (Increase Rank, Decrease File)
        for (int i = 1; i < (move->end_coordinate.file + 1) && i < (8 - move->end_coordinate.rank); i++)
        {
            // Checks every tile in the up right direction. If it has a bishop of the same colour on that tile, then it passes true.
            if (board->data[move->end_coordinate.rank + i][move->end_coordinate.file - i].piece_type == PIECE_BISHOP && board->data[move->end_coordinate.rank + i][move->end_coordinate.file - i].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank + i;
                    move->start_coordinate.file = move->end_coordinate.file - i;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file - i == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank + i;
                        move->start_coordinate.file = move->end_coordinate.file - i;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank + i][move->end_coordinate.file - i].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        // LEFT_DOWN CHECK (Decrease Rank, Decrease File)
        for (int i = 1; i < move->end_coordinate.file + 1 && i < move->end_coordinate.rank + 1; i++)
        {
            // Checks every tile in the up right direction. If it has a bishop of the same colour on that tile, then it passes true.
            if (board->data[move->end_coordinate.rank - i][move->end_coordinate.file - i].piece_type == PIECE_BISHOP && board->data[move->end_coordinate.rank - i][move->end_coordinate.file - i].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank - i;
                    move->start_coordinate.file = move->end_coordinate.file - i;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file - i == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank - i;
                        move->start_coordinate.file = move->end_coordinate.file - i;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank - i][move->end_coordinate.file - i].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        break;

    // Check all pieces orthagonally from the end square
    case PIECE_ROOK:
        // Check Up (Increase rank)
        for (int i = 1; i < 8 - move->end_coordinate.rank; i++)
        {
            if (board->data[move->end_coordinate.rank + i][move->end_coordinate.file].piece_type == PIECE_ROOK && board->data[move->end_coordinate.rank + i][move->end_coordinate.file].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank + i;
                    move->start_coordinate.file = move->end_coordinate.file;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank + i;
                        move->start_coordinate.file = move->end_coordinate.file;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank + i][move->end_coordinate.file].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        // Check Right (Increase file)
        for (int i = 1; i < 8 - move->end_coordinate.file; i++)
        {
            if (board->data[move->end_coordinate.rank][move->end_coordinate.file + i].piece_type == PIECE_ROOK && board->data[move->end_coordinate.rank][move->end_coordinate.file + i].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank;
                    move->start_coordinate.file = move->end_coordinate.file + i;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file + i == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank;
                        move->start_coordinate.file = move->end_coordinate.file + i;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank][move->end_coordinate.file + i].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        // Check Down (Decrease Rank)
        for (int i = 1; i <= move->end_coordinate.rank; i++)
        {
            if (board->data[move->end_coordinate.rank - i][move->end_coordinate.file].piece_type == PIECE_ROOK && board->data[move->end_coordinate.rank - i][move->end_coordinate.file].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank - i;
                    move->start_coordinate.file = move->end_coordinate.file;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank - i;
                        move->start_coordinate.file = move->end_coordinate.file;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank - i][move->end_coordinate.file].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        // Check Left (Decrease File)
        for (int i = 1; i <= move->end_coordinate.file; i++)
        {
            if (board->data[move->end_coordinate.rank][move->end_coordinate.file - i].piece_type == PIECE_ROOK && board->data[move->end_coordinate.rank][move->end_coordinate.file - i].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank;
                    move->start_coordinate.file = move->end_coordinate.file - i;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file - i == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank;
                        move->start_coordinate.file = move->end_coordinate.file - i;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank][move->end_coordinate.file - i].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        break;

    // Check the 8 squares around the end square
    case PIECE_KNIGHT:
        // Checking all 8 squares individually is a hacky solution, but I am fucking tired as shit and I don't care anymore
        // This checks each square individually, unless that square index is out of range.
        // Top-Top Right Square Check (Rank+2, File +1)
        if (move->end_coordinate.rank + 2 < 8 && move->end_coordinate.file + 1 < 8)
        {
            if (board->data[move->end_coordinate.rank + 2][move->end_coordinate.file + 1].piece_type == PIECE_KNIGHT && board->data[move->end_coordinate.rank + 2][move->end_coordinate.file + 1].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank + 2;
                    move->start_coordinate.file = move->end_coordinate.file + 1;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file + 1 == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank + 2;
                        move->start_coordinate.file = move->end_coordinate.file + 1;
                    }
                }
            }
        }
        // Lower-Top Right Square Check (Rank+1, File +2)
        if (move->end_coordinate.rank + 1 < 8 && move->end_coordinate.file + 2 < 8)
        {
            if (board->data[move->end_coordinate.rank + 1][move->end_coordinate.file + 2].piece_type == PIECE_KNIGHT && board->data[move->end_coordinate.rank + 1][move->end_coordinate.file + 2].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank + 1;
                    move->start_coordinate.file = move->end_coordinate.file + 2;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file + 2 == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank + 1;
                        move->start_coordinate.file = move->end_coordinate.file + 2;
                    }
                }
            }
        }
        // Top-Lower Right Square Check (Rank-1, File +2)
        if (move->end_coordinate.rank - 1 >= 0 && move->end_coordinate.file + 2 < 8)
        {
            if (board->data[move->end_coordinate.rank - 1][move->end_coordinate.file + 2].piece_type == PIECE_KNIGHT && board->data[move->end_coordinate.rank - 1][move->end_coordinate.file + 2].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank - 1;
                    move->start_coordinate.file = move->end_coordinate.file + 2;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file + 2 == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank - 1;
                        move->start_coordinate.file = move->end_coordinate.file + 2;
                    }
                }
            }
        }
        // Lower-Lower Right Square Check (Rank -2, File +1)
        if (move->end_coordinate.rank - 2 >= 0 && move->end_coordinate.file + 1 < 8)
        {
            if (board->data[move->end_coordinate.rank - 2][move->end_coordinate.file + 1].piece_type == PIECE_KNIGHT && board->data[move->end_coordinate.rank - 2][move->end_coordinate.file + 1].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank - 2;
                    move->start_coordinate.file = move->end_coordinate.file + 1;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file + 1 == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank - 2;
                        move->start_coordinate.file = move->end_coordinate.file + 1;
                    }
                }
            }
        }
        // Top-Top Left Square Check (Rank+2, File -1)
        if (move->end_coordinate.rank + 2 < 8 && move->end_coordinate.file - 1 >= 0)
        {
            if (board->data[move->end_coordinate.rank + 2][move->end_coordinate.file - 1].piece_type == PIECE_KNIGHT && board->data[move->end_coordinate.rank + 2][move->end_coordinate.file - 1].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank + 2;
                    move->start_coordinate.file = move->end_coordinate.file - 1;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file - 1 == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank + 2;
                        move->start_coordinate.file = move->end_coordinate.file - 1;
                    }
                }
            }
        }
        // Lower-Top Left Square Check (Rank+1, File-2)
        if (move->end_coordinate.rank + 1 < 8 && move->end_coordinate.file + 2 >= 0)
        {
            if (board->data[move->end_coordinate.rank + 1][move->end_coordinate.file - 2].piece_type == PIECE_KNIGHT && board->data[move->end_coordinate.rank + 1][move->end_coordinate.file - 2].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank + 1;
                    move->start_coordinate.file = move->end_coordinate.file - 2;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file - 2 == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank + 1;
                        move->start_coordinate.file = move->end_coordinate.file - 2;
                    }
                }
            }
        }
        // Top-Lower Left Square Check (Rank -1, File -2)
        if (move->end_coordinate.rank - 1 >= 0 && move->end_coordinate.file - 2 >= 0)
        {
            if (board->data[move->end_coordinate.rank - 1][move->end_coordinate.file - 2].piece_type == PIECE_KNIGHT && board->data[move->end_coordinate.rank - 1][move->end_coordinate.file - 2].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank - 1;
                    move->start_coordinate.file = move->end_coordinate.file - 2;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file - 2 == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank - 1;
                        move->start_coordinate.file = move->end_coordinate.file - 2;
                    }
                }
            }
        }
        // Lower-Lower Left Square Check (Rank -2, File -1 )
        if (move->end_coordinate.rank - 2 >= 0 && move->end_coordinate.file - 1 >= 0)
        {
            if (board->data[move->end_coordinate.rank - 2][move->end_coordinate.file - 1].piece_type == PIECE_KNIGHT && board->data[move->end_coordinate.rank - 2][move->end_coordinate.file - 1].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank - 2;
                    move->start_coordinate.file = move->end_coordinate.file - 1;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file - 1 == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank - 2;
                        move->start_coordinate.file = move->end_coordinate.file - 1;
                    }
                }
            }
        }
        break;

    // Repeat the same logic from bishops and rooks, together!
    case PIECE_QUEEN:
        // RIGHT_UP CHECK (Increase Rank and File)
        for (int i = 1; i < (8 - move->end_coordinate.file) && i < (8 - move->end_coordinate.rank); i++)
        {
            // Checks every tile in the up right direction. If it has a bishop of the same colour on that tile, then it passes true.
            if (board->data[move->end_coordinate.rank + i][move->end_coordinate.file + i].piece_type == PIECE_QUEEN && board->data[move->end_coordinate.rank + i][move->end_coordinate.file + i].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank + i;
                    move->start_coordinate.file = move->end_coordinate.file + i;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file + i == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank + i;
                        move->start_coordinate.file = move->end_coordinate.file + i;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank + i][move->end_coordinate.file + i].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        // RIGHT_DOWN CHECK (Decrese Rank, Increase File)
        for (int i = 1; i < (8 - move->end_coordinate.file) && i < move->end_coordinate.rank + 1; i++)
        {
            // Checks every tile in the up right direction. If it has a bishop of the same colour on that tile, then it passes true.
            if (board->data[move->end_coordinate.rank - i][move->end_coordinate.file + i].piece_type == PIECE_QUEEN && board->data[move->end_coordinate.rank - i][move->end_coordinate.file + i].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank - i;
                    move->start_coordinate.file = move->end_coordinate.file + i;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file + i == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank - i;
                        move->start_coordinate.file = move->end_coordinate.file + i;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank - i][move->end_coordinate.file + i].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        // LEFT_UP CHECK (Increase Rank, Decrease File)
        for (int i = 1; i < move->end_coordinate.file + 1 && i < (8 - move->end_coordinate.rank); i++)
        {
            // Checks every tile in the up right direction. If it has a bishop of the same colour on that tile, then it passes true.
            if (board->data[move->end_coordinate.rank + i][move->end_coordinate.file - i].piece_type == PIECE_QUEEN && board->data[move->end_coordinate.rank + i][move->end_coordinate.file - i].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank + i;
                    move->start_coordinate.file = move->end_coordinate.file - i;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file - i == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank + i;
                        move->start_coordinate.file = move->end_coordinate.file - i;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank + i][move->end_coordinate.file - i].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        // LEFT_DOWN CHECK (Decrease Rank, Decrease File)
        for (int i = 1; i < move->end_coordinate.file + 1 && i < move->end_coordinate.rank + 1; i++)
        {
            // Checks every tile in the up right direction. If it has a bishop of the same colour on that tile, then it passes true.
            if (board->data[move->end_coordinate.rank - i][move->end_coordinate.file - i].piece_type == PIECE_QUEEN && board->data[move->end_coordinate.rank - i][move->end_coordinate.file - i].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank - i;
                    move->start_coordinate.file = move->end_coordinate.file - i;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file - i == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank - i;
                        move->start_coordinate.file = move->end_coordinate.file - i;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank - i][move->end_coordinate.file - i].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        // Check Up (Increase rank)
        for (int i = 1; i < 8 - move->end_coordinate.rank; i++)
        {
            if (board->data[move->end_coordinate.rank + i][move->end_coordinate.file].piece_type == PIECE_QUEEN && board->data[move->end_coordinate.rank + i][move->end_coordinate.file].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank + i;
                    move->start_coordinate.file = move->end_coordinate.file;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank + i;
                        move->start_coordinate.file = move->end_coordinate.file;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank + i][move->end_coordinate.file].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        // Check Right (Increase file)
        for (int i = 1; i < 8 - move->end_coordinate.file; i++)
        {
            if (board->data[move->end_coordinate.rank][move->end_coordinate.file + i].piece_type == PIECE_QUEEN && board->data[move->end_coordinate.rank][move->end_coordinate.file + i].piece_color == board->data[move->end_coordinate.rank][move->end_coordinate.file + i].piece_color)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank;
                    move->start_coordinate.file = move->end_coordinate.file + i;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file + i == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank;
                        move->start_coordinate.file = move->end_coordinate.file + i;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank][move->end_coordinate.file + i].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        // Check Down (Decrease Rank)
        for (int i = 1; i < move->end_coordinate.rank + 1; i++)
        {
            if (board->data[move->end_coordinate.rank - i][move->end_coordinate.file].piece_type == PIECE_QUEEN && board->data[move->end_coordinate.rank - i][move->end_coordinate.file].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank - i;
                    move->start_coordinate.file = move->end_coordinate.file;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank - i;
                        move->start_coordinate.file = move->end_coordinate.file;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank - i][move->end_coordinate.file].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        // Check Left (Decrease File)
        for (int i = 1; i < move->end_coordinate.file + 1; i++)
        {
            if (board->data[move->end_coordinate.rank][move->end_coordinate.file - i].piece_type == PIECE_QUEEN && board->data[move->end_coordinate.rank][move->end_coordinate.file - i].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank;
                    move->start_coordinate.file = move->end_coordinate.file - i;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file - i == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank;
                        move->start_coordinate.file = move->end_coordinate.file - i;
                    }
                }
            }
            else if (board->data[move->end_coordinate.rank][move->end_coordinate.file - i].piece_type != EMPTY_SPOT)
            {
                i = 8;
            }
        }
        break;

    // Check all 8 spaces around the square, again doing a hacky solution bc I don't care anymore
    case PIECE_KING:
        // Top Right (+1, +1)
        if (move->end_coordinate.rank + 1 < 8 && move->end_coordinate.file + 1 < 8)
        {
            if (board->data[move->end_coordinate.rank + 1][move->end_coordinate.file + 1].piece_type == PIECE_KING && board->data[move->end_coordinate.rank + 1][move->end_coordinate.file + 1].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank + 1;
                    move->start_coordinate.file = move->end_coordinate.file + 1;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file + 1 == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank + 1;
                        move->start_coordinate.file = move->end_coordinate.file + 1;
                    }
                }
            }
        }
        // Top Mid (+1, )
        if (move->end_coordinate.rank + 1 < 8)
        {
            if (board->data[move->end_coordinate.rank + 1][move->end_coordinate.file].piece_type == PIECE_KING && board->data[move->end_coordinate.rank + 1][move->end_coordinate.file].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank + 1;
                    move->start_coordinate.file = move->end_coordinate.file;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank + 1;
                        move->start_coordinate.file = move->end_coordinate.file;
                    }
                }
            }
        }
        // Top Left (+1, -1)
        if (move->end_coordinate.rank + 1 < 8 && move->end_coordinate.file - 1 >= 0)
        {
            if (board->data[move->end_coordinate.rank + 1][move->end_coordinate.file - 1].piece_type == PIECE_KING && board->data[move->end_coordinate.rank + 1][move->end_coordinate.file - 1].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank + 1;
                    move->start_coordinate.file = move->end_coordinate.file - 1;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file - 1 == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank + 1;
                        move->start_coordinate.file = move->end_coordinate.file - 1;
                    }
                }
            }
        }
        // Middle Right ( ,+1)
        if (move->end_coordinate.file + 1 < 8)
        {
            if (board->data[move->end_coordinate.rank][move->end_coordinate.file + 1].piece_type == PIECE_KING && board->data[move->end_coordinate.rank][move->end_coordinate.file + 1].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank;
                    move->start_coordinate.file = move->end_coordinate.file + 1;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file + 1 == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank;
                        move->start_coordinate.file = move->end_coordinate.file + 1;
                    }
                }
            }
        }
        // Middle Left ( ,-1)
        if (move->end_coordinate.file - 1 >= 0)
        {
            if (board->data[move->end_coordinate.rank][move->end_coordinate.file - 1].piece_type == PIECE_KING && board->data[move->end_coordinate.rank][move->end_coordinate.file - 1].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank;
                    move->start_coordinate.file = move->end_coordinate.file - 1;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file - 1 == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank;
                        move->start_coordinate.file = move->end_coordinate.file - 1;
                    }
                }
            }
        }
        // Bottom Right (-1, +1)
        if (move->end_coordinate.rank - 1 >= 0 && move->end_coordinate.file + 1 < 8)
        {
            if (board->data[move->end_coordinate.rank - 1][move->end_coordinate.file + 1].piece_type == PIECE_KING && board->data[move->end_coordinate.rank - 1][move->end_coordinate.file + 1].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank - 1;
                    move->start_coordinate.file = move->end_coordinate.file + 1;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file + 1 == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank - 1;
                        move->start_coordinate.file = move->end_coordinate.file + 1;
                    }
                }
            }
        }
        // Bottom Mid (-1, )
        if (move->end_coordinate.rank - 1 >= 0)
        {
            if (board->data[move->end_coordinate.rank - 1][move->end_coordinate.file].piece_type == PIECE_KING && board->data[move->end_coordinate.rank - 1][move->end_coordinate.file].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank - 1;
                    move->start_coordinate.file = move->end_coordinate.file;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank - 1;
                        move->start_coordinate.file = move->end_coordinate.file;
                    }
                }
            }
        }
        // Bottom Left (-1, -1)
        if (move->end_coordinate.rank - 1 >= 0 && move->end_coordinate.file - 1 >= 0)
        {
            if (board->data[move->end_coordinate.rank - 1][move->end_coordinate.file - 1].piece_type == PIECE_KING && board->data[move->end_coordinate.rank - 1][move->end_coordinate.file - 1].piece_color == board->next_move_player)
            {
                // If the ambiguity check is false, the expected behaviour is only one piece being found (If total_pieces>1, it will cause an exception), which will be saved in the start coordinate
                if (move->ambiguity_check == false)
                {
                    total_pieces++;
                    move->start_coordinate.rank = move->end_coordinate.rank - 1;
                    move->start_coordinate.file = move->end_coordinate.file - 1;
                }
                // If the ambiguity check is true, the expected behaviour is the piece will be in the file as the ambiguity identifier. Again, if multiple pieces are in the same file it will raise an exception
                if (move->ambiguity_check == true)
                {
                    if (move->end_coordinate.file - 1 == move->ambiguity_identifier)
                    {
                        total_pieces++;
                        move->start_coordinate.rank = move->end_coordinate.rank - 1;
                        move->start_coordinate.file = move->end_coordinate.file - 1;
                    }
                }
            }
        }
        break;
    }
    return total_pieces;
}

void board_complete_move(struct chess_board *board, struct chess_move *move)
{

    // Num pieces is initialised here. It will be set equal to the value of int find_pieces(). This function outputs how many of a specific piece can move to an end coordinate, and passes by reference the start coordinate of the first one it finds back
    // It also has logic for if there is an ambiguity identifier for the starting file, where it only increments if the piece is in that file.
    // If the value of pieces found is 0 or greater than 1 (i.e 2+) then it will cause error behaviour, as that means there are multiple ways of completing the move
    int num_pieces;
    //  Moves will be completed based on what type of move was input, this makes checks a lot easier
    switch (move->move_type)
    {
    // Very long definition of how a pawn moves. TODO Other pieces will be found using an "int find_piece()" which will return how many of a specific piece could legally move to a square
    // This checks that the indicated move is not on the board edge (No pawns available), then it checks if there is a pawn a space behind it, and if the end square is in the centre, it checks two spaces.
    // If now pawn is found, it is a move completion error.
    case PAWN_MOVE:
        switch (board->next_move_player)
        {
        case PLAYER_WHITE:
            if ((move->end_coordinate.rank - 1) < 0 || board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_type != EMPTY_SPOT)
                panicf("move completion error: white pawn to %c%d", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
            else if (board->data[move->end_coordinate.rank - 1][move->end_coordinate.file].piece_type == PIECE_PAWN && board->data[move->end_coordinate.rank - 1][move->end_coordinate.file].piece_color == PLAYER_WHITE)
            {
                move->start_coordinate.rank = move->end_coordinate.rank - 1;
                move->start_coordinate.file = move->end_coordinate.file;
                board->data[move->start_coordinate.rank][move->start_coordinate.file].capabilities.just_double_moved = false;
            }
            else if (move->end_coordinate.rank == 3 && board->data[move->end_coordinate.rank - 2][move->end_coordinate.file].piece_type == PIECE_PAWN && board->data[move->end_coordinate.rank - 2][move->end_coordinate.file].piece_color == PLAYER_WHITE)
            {
                move->start_coordinate.rank = move->end_coordinate.rank - 2;
                move->start_coordinate.file = move->end_coordinate.file;
                board->data[move->end_coordinate.rank][move->end_coordinate.file].capabilities.just_double_moved = true;
                // Ensure that whenever a pawn moves singly, it turns Just double moved to false
            }
            else
                panicf("move completion error: white pawn to %c%d", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
            break;

        case PLAYER_BLACK:
            if ((move->end_coordinate.rank + 1) > 7 || board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_type != EMPTY_SPOT)
                panicf("Move completion error: black pawn to %c%d", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
            else if (board->data[move->end_coordinate.rank + 1][move->end_coordinate.file].piece_type == PIECE_PAWN && board->data[move->end_coordinate.rank + 1][move->end_coordinate.file].piece_color == PLAYER_BLACK)
            {
                move->start_coordinate.rank = move->end_coordinate.rank + 1;
                move->start_coordinate.file = move->end_coordinate.file;
                board->data[move->start_coordinate.rank][move->start_coordinate.file].capabilities.just_double_moved = false;
            }
            else if (move->end_coordinate.rank == 4 && board->data[move->end_coordinate.rank + 2][move->end_coordinate.file].piece_type == PIECE_PAWN && board->data[move->end_coordinate.rank + 2][move->end_coordinate.file].piece_color == PLAYER_BLACK)
            {
                move->start_coordinate.rank = move->end_coordinate.rank + 2;
                move->start_coordinate.file = move->end_coordinate.file;
                board->data[move->end_coordinate.rank][move->end_coordinate.file].capabilities.just_double_moved = true;
            }
            else
                panicf("move completion error: black pawn to %c%d\n", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
            break;
        }
        break;
    case PIECE_MOVE_UNAMBIG:
    {
        num_pieces = find_piece(move, board);
        if (num_pieces == 0 || num_pieces > 1 || board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_type != EMPTY_SPOT)
        {
            panicf("%s %s to %c%d", player_string(board->next_move_player), piece_string(move->piece_type), move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
        }

        break;
    }
    // Ensures pawn is moving to last rank
    case PAWN_MOVE_AND_PROMOTE:
        switch (board->next_move_player)
        {
        case PLAYER_WHITE:
            if ((move->end_coordinate.rank - 1) < 0 || board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_type != EMPTY_SPOT)
                panicf("move completion error: white pawn to %c%d", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
            else if (board->data[move->end_coordinate.rank - 1][move->end_coordinate.file].piece_type == PIECE_PAWN && board->data[move->end_coordinate.rank - 1][move->end_coordinate.file].piece_color == PLAYER_WHITE && move->end_coordinate.rank == 7)
            {
                move->start_coordinate.rank = move->end_coordinate.rank - 1;
                move->start_coordinate.file = move->end_coordinate.file;
                board->data[move->start_coordinate.rank][move->start_coordinate.file].capabilities.just_double_moved = false;
            }
            else
                panicf("move completion error: white pawn to %c%d", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
            break;

        case PLAYER_BLACK:
            if ((move->end_coordinate.rank + 1) > 7 || board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_type != EMPTY_SPOT)
                panicf("move completion error: black pawn to %c%d", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
            else if (board->data[move->end_coordinate.rank + 1][move->end_coordinate.file].piece_type == PIECE_PAWN && board->data[move->end_coordinate.rank + 1][move->end_coordinate.file].piece_color == PLAYER_BLACK && move->end_coordinate.rank == 0)
            {
                move->start_coordinate.rank = move->end_coordinate.rank + 1;
                move->start_coordinate.file = move->end_coordinate.file;
                board->data[move->start_coordinate.rank][move->start_coordinate.file].capabilities.just_double_moved = false;
            }
            else
                panicf("move completion error: black pawn to %c%d\n", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
            break;
        }
        break;
    // Has logic for both regular and en passant pawn captures
    case PAWN_CAPTURE:
        struct board_coordinate coordinate = move->end_coordinate;
        {
            switch (board->next_move_player)
            {
            case PLAYER_WHITE:
                if ((move->end_coordinate.rank - 1) < 0)
                    panicf("move completion error: white pawn to %c%d", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
                else if (board->data[coordinate.rank][coordinate.file].piece_type == EMPTY_SPOT && board->data[(coordinate.rank - 1)][coordinate.file].capabilities.just_double_moved == true && board->data[(coordinate.rank - 1)][coordinate.file + (move->ambiguity_identifier - coordinate.file)].piece_type == PIECE_PAWN && board->data[coordinate.rank - 1][coordinate.file].piece_color != board->next_move_player)
                {
                    move->start_coordinate.rank = coordinate.rank - 1;
                    move->start_coordinate.file = coordinate.file + (move->ambiguity_identifier - coordinate.file);
                    move->en_passant_check = true;
                    move->captured_pawn_coord.rank = coordinate.rank - 1;
                    move->captured_pawn_coord.file = coordinate.file;
                    board->data[move->end_coordinate.rank - 1][move->end_coordinate.file].capabilities.just_double_moved = false;
                }
                else if (board->data[coordinate.rank][coordinate.file].piece_type != EMPTY_SPOT && board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_color != board->next_move_player && board->data[coordinate.rank - 1][coordinate.file + (move->ambiguity_identifier - coordinate.file)].piece_type == PIECE_PAWN && board->data[coordinate.rank - 1][coordinate.file + (move->ambiguity_identifier - coordinate.file)].piece_color == board->next_move_player)
                {
                    move->start_coordinate.rank = coordinate.rank - 1;
                    move->start_coordinate.file = coordinate.file + (move->ambiguity_identifier - coordinate.file);
                    board->data[move->start_coordinate.rank][move->start_coordinate.file].capabilities.just_double_moved = false;
                }
                else
                    panicf("move completion error: white pawn to %c%d", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
                break;
            case PLAYER_BLACK:
                if ((move->end_coordinate.rank + 1) > 7)
                    panicf("move completion error: black pawn to %c%d", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
                else if (board->data[coordinate.rank][coordinate.file].piece_type == EMPTY_SPOT && board->data[coordinate.rank + 1][coordinate.file].capabilities.just_double_moved == true && board->data[coordinate.rank - 1][coordinate.file + (move->ambiguity_identifier - coordinate.file)].piece_type == PIECE_PAWN && board->data[move->end_coordinate.rank + 1][move->end_coordinate.file].piece_color != board->next_move_player)
                {
                    move->start_coordinate.rank = coordinate.rank + 1;
                    move->start_coordinate.file = coordinate.file + (move->ambiguity_identifier - coordinate.file);
                    move->en_passant_check = true;
                    move->captured_pawn_coord.rank = coordinate.rank + 1;
                    move->captured_pawn_coord.file = coordinate.file;
                    board->data[move->end_coordinate.rank + 1][move->end_coordinate.file].capabilities.just_double_moved = false;
                }
                else if (board->data[coordinate.rank][coordinate.file].piece_type != EMPTY_SPOT && board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_color != board->next_move_player && board->data[coordinate.rank + 1][coordinate.file + (move->ambiguity_identifier - coordinate.file)].piece_type == PIECE_PAWN && board->data[coordinate.rank + 1][coordinate.file + (move->ambiguity_identifier - coordinate.file)].piece_color == board->next_move_player)
                {
                    move->start_coordinate.rank = coordinate.rank + 1;
                    move->start_coordinate.file = coordinate.file + (move->ambiguity_identifier - coordinate.file);
                    board->data[move->start_coordinate.rank][move->start_coordinate.file].capabilities.just_double_moved = false;
                }
                else
                    panicf("move completion error: black pawn to %c%d", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
                break;
            }
        }
        break;
    // Checks that there is only 1 piece in the designated file, and then moves
    case PIECE_MOVE_AMBIG:
    {
        num_pieces = find_piece(move, board);
        if (num_pieces == 0 || num_pieces > 1 || board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_type != EMPTY_SPOT)
        {
            panicf("%s %s to %c%d", player_string(board->next_move_player), piece_string(move->piece_type), move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
        }
        break;
    }
    // Ensures there is a piece to be captured
    case PIECE_CAPTURE:
    {
        num_pieces = find_piece(move, board);
        if (num_pieces == 0 || num_pieces > 1 || board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_type == EMPTY_SPOT || board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_color == board->next_move_player)
        {
            panicf("%s %s to %c%d", player_string(board->next_move_player), piece_string(move->piece_type), move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
        }
        break;
    }
    // Ensures the pawn is moving to the last rank, and that they are capturing
    case PAWN_CAPTURE_AND_PROMOTE:
        struct board_coordinate coordinate2 = move->end_coordinate;
        {
            switch (board->next_move_player)
            {
            case PLAYER_WHITE:
                if ((move->end_coordinate.rank - 1) < 0)
                    panicf("move completion error: white pawn to %c%d", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
                else if (board->data[coordinate2.rank][coordinate2.file].piece_type != EMPTY_SPOT && board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_color != board->next_move_player && board->data[coordinate2.rank - 1][coordinate2.file + (move->ambiguity_identifier - coordinate2.file)].piece_type == PIECE_PAWN && board->data[coordinate2.rank - 1][coordinate2.file + (move->ambiguity_identifier - coordinate2.file)].piece_color == board->next_move_player && move->end_coordinate.rank == 7)
                {
                    move->start_coordinate.rank = coordinate2.rank - 1;
                    move->start_coordinate.file = coordinate2.file + (move->ambiguity_identifier - coordinate2.file);
                }
                else
                    panicf("move completion error: white pawn to %c%d", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
                break;
            case PLAYER_BLACK:
                if ((move->end_coordinate.rank + 1) > 7)
                    panicf("move completion error: black pawn to %c%d", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
                else if (board->data[coordinate2.rank][coordinate2.file].piece_type != EMPTY_SPOT && board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_color != board->next_move_player && board->data[coordinate2.rank + 1][coordinate2.file + (move->ambiguity_identifier - coordinate2.file)].piece_type == PIECE_PAWN && board->data[coordinate2.rank + 1][coordinate2.file + (move->ambiguity_identifier - coordinate2.file)].piece_color == board->next_move_player && move->end_coordinate.rank == 0)
                {
                    move->start_coordinate.rank = coordinate2.rank + 1;
                    move->start_coordinate.file = coordinate2.file + (move->ambiguity_identifier - coordinate2.file);
                }
                else
                    panicf("move completion error: black pawn to %c%d", move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
                break;
            }
        }
        break;
    // For if a piece is capturing unambiguously, ensures there is a piece on the tile they are taking
    case PIECE_CAPTURE_UNAMBIG:
        num_pieces = find_piece(move, board);
        if (num_pieces == 0 || num_pieces > 1 || board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_type == EMPTY_SPOT || board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_color == board->next_move_player)
        {
            panicf("%s %s to %c%d", player_string(board->next_move_player), piece_string(move->piece_type), move->end_coordinate.file + 'a', move->end_coordinate.rank + 1);
        }
        break;

    // Logic for if a short castle is input, ensures that there are no pieces in the way, and that the king is not moving from or through check
    case SHORT_CASTLE:
        switch (board->next_move_player)
        {
        case (PLAYER_WHITE):
            if (board->data[0][4].piece_type == PIECE_KING && board->data[0][7].piece_type == PIECE_ROOK && board->data[0][4].capabilities.has_moved == false && board->data[0][7].capabilities.has_moved == false && board->data[0][4].black_threatened == false && board->data[0][5].black_threatened == false && board->data[0][6].black_threatened == false && board->data[0][5].piece_type == EMPTY_SPOT && board->data[0][6].piece_type == EMPTY_SPOT)
            {
                move->end_coordinate.rank = 0;
                move->end_coordinate.file = 6;
                move->start_coordinate.rank = 0;
                move->start_coordinate.file = 4;
                move->rook_end_coordinate.rank = 0;
                move->rook_end_coordinate.file = 5;
                move->rook_start_coordinate.rank = 0;
                move->rook_start_coordinate.file = 7;
            }
            else
            {
                panicf("illegal move: white king from e1 to g1");
            }
            break;
        case (PLAYER_BLACK):
            if (board->data[7][4].piece_type == PIECE_KING && board->data[7][7].piece_type == PIECE_ROOK && board->data[7][4].capabilities.has_moved == false && board->data[7][7].capabilities.has_moved == false && board->data[7][4].white_threatened == false && board->data[7][5].white_threatened == false && board->data[7][6].white_threatened == false && board->data[7][5].piece_type == EMPTY_SPOT && board->data[7][6].piece_type == EMPTY_SPOT)
            {
                move->end_coordinate.rank = 7;
                move->end_coordinate.file = 6;
                move->start_coordinate.rank = 7;
                move->start_coordinate.file = 4;
                move->rook_end_coordinate.rank = 7;
                move->rook_end_coordinate.file = 5;
                move->rook_start_coordinate.rank = 7;
                move->rook_start_coordinate.file = 7;
            }
            else
            {
                panicf("illegal move: black king from e8 to g8");
            }
            break;
        }
        break;
    // Logic for if a long castle is input, ensures that there are no pieces in the way, and that the king is not moving from or through check
    case LONG_CASTLE:
        switch (board->next_move_player)
        {
        case (PLAYER_WHITE):
            if (board->data[0][4].piece_type == PIECE_KING && board->data[0][0].piece_type == PIECE_ROOK && board->data[0][4].capabilities.has_moved == false && board->data[0][0].capabilities.has_moved == false && board->data[0][4].black_threatened == false && board->data[0][3].black_threatened == false && board->data[0][2].black_threatened == false && board->data[0][1].black_threatened == false && board->data[0][3].piece_type == EMPTY_SPOT && board->data[0][2].piece_type == EMPTY_SPOT && board->data[0][1].piece_type == EMPTY_SPOT)
            {
                move->end_coordinate.rank = 0;
                move->end_coordinate.file = 2;
                move->start_coordinate.rank = 0;
                move->start_coordinate.file = 4;
                move->rook_end_coordinate.rank = 0;
                move->rook_end_coordinate.file = 3;
                move->rook_start_coordinate.rank = 0;
                move->rook_start_coordinate.file = 0;
            }
            else
            {
                panicf("illegal move: white king from e1 to b1");
            }
            break;
        case (PLAYER_BLACK):
            if (board->data[0][4].piece_type == PIECE_KING && board->data[0][0].piece_type == PIECE_ROOK && board->data[0][4].capabilities.has_moved == false && board->data[0][0].capabilities.has_moved == false && board->data[0][4].white_threatened == false && board->data[0][3].white_threatened == false && board->data[0][2].white_threatened == false && board->data[0][1].white_threatened == false && board->data[0][3].piece_type == EMPTY_SPOT && board->data[0][2].piece_type == EMPTY_SPOT && board->data[0][1].piece_type == EMPTY_SPOT)
            {
                move->end_coordinate.rank = 7;
                move->end_coordinate.file = 2;
                move->start_coordinate.rank = 7;
                move->start_coordinate.file = 4;
                move->rook_end_coordinate.rank = 7;
                move->rook_end_coordinate.file = 3;
                move->rook_start_coordinate.rank = 7;
                move->rook_start_coordinate.file = 0;
            }
            else
            {
                panicf("illegal move: black king from e8 to b8");
            }
            break;
        }
        break;
    }

    printf("%d %d", move->start_coordinate.file, move->start_coordinate.rank);
    printf("%d %d\n", move->end_coordinate.file, move->end_coordinate.rank);
}

void board_apply_move(struct chess_board *board, struct chess_move *move)
{
    // ENSURE TO UPDATE PIECES AS HAVING MOVED IN THIS FUNCTION
    // Erases the value at the start coordinate, and moves it to the end coordinate.
    board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_type = move->piece_type;
    board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_color = board->next_move_player;
    board->data[move->end_coordinate.rank][move->end_coordinate.file].capabilities.has_moved = true;
    board->data[move->start_coordinate.rank][move->start_coordinate.file].piece_type = EMPTY_SPOT;
    board->data[move->start_coordinate.rank][move->start_coordinate.file].piece_color = PLAYER_NONE;
    // Sub-routine for if the rook also needs to move
    if (move->castle_check == true)
    {
        board->data[move->rook_end_coordinate.rank][move->rook_end_coordinate.file].piece_type = PIECE_ROOK;
        board->data[move->rook_end_coordinate.rank][move->rook_end_coordinate.file].piece_color = board->next_move_player;
        board->data[move->rook_end_coordinate.rank][move->rook_end_coordinate.file].capabilities.has_moved = true;
        board->data[move->rook_start_coordinate.rank][move->rook_start_coordinate.file].piece_type = EMPTY_SPOT;
        board->data[move->rook_start_coordinate.rank][move->rook_start_coordinate.file].piece_color = PLAYER_NONE;
    }
    // Sub routine to change the piece from a pawn to the specified piece
    if (move->promotion_check == true)
    {
        board->data[move->end_coordinate.rank][move->end_coordinate.file].piece_type = move->promotion_identifier;
    }
    // Removes the pawn in the sqaure below the capture for en-passant
    if (move->en_passant_check == true)
    {
        board->data[move->captured_pawn_coord.rank][move->captured_pawn_coord.file].piece_type = EMPTY_SPOT;
    }
    // This code is now redundant because I moved where illegal move checks happen, but I didn't want to rewrite the code, so I kept it
    // Stores the previous move information for illegal move output
    move->previous_move_end.rank = move->end_coordinate.rank;
    move->previous_move_end.file = move->end_coordinate.file;
    move->previous_move_start.rank = move->start_coordinate.rank;
    move->previous_move_start.file = move->start_coordinate.file;
    move->previous_player = board->next_move_player;
    move->previous_piece = move->piece_type;
    // Illegal previous move check
    update_threat_range(board);
    // Checks if the king is in danger after the move has been applied, if he still is it's an illegal move!
    // It is alright to have this at the end of apply move, since if the move IS checkmate (i.e no moves are legal following it) that will be the last input
    // Since it will be the opposing player putting them in check/mate, there will be no issues
    for (int rank = 0; rank < 8; rank++)
    {
        for (int file = 0; file < 8; file++)
        {
            if (board->data[rank][file].piece_type == PIECE_KING && board->data[rank][file].piece_color == move->previous_player)
            {
                if (move->previous_player == PLAYER_WHITE)
                {
                    if (board->data[rank][file].black_threatened == true)
                    {
                        panicf("illegal move: %s %s from %c%d to %c%d", player_string(move->previous_player), piece_string(move->previous_piece), move->previous_move_start.file + 'a', move->previous_move_start.rank + 1, move->previous_move_end.file + 'a', move->previous_move_end.rank + 1);
                    }
                }
                if (move->previous_player == PLAYER_BLACK)
                {
                    if (board->data[rank][file].white_threatened == true)
                    {
                        panicf("illegal move: %s %s from %c%d to %c%d", player_string(move->previous_player), piece_string(move->previous_piece), move->previous_move_start.file + 'a', move->previous_move_start.rank + 1, move->previous_move_end.file + 'a', move->previous_move_end.rank + 1);
                    }
                }
            }
        }
    }
    // Swaps who is playing
    board_print(board);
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

void move_possible(struct chess_board *board, int i_rank, int i_file, int rank, int file, bool *legal_moves, int king_rank, int king_file)
{
    if (*legal_moves == true)
        return;

    // Check ranges
    if (rank < 0 || rank > 7 || file < 0 || file > 7)
        return;

    // Define old/new board spots
    struct board_spot new = board->data[rank][file];
    // Can only capture opposite pieces
    if ((new.piece_color == PLAYER_BLACK && board->next_move_player == PLAYER_WHITE) || (new.piece_color == PLAYER_WHITE && board->next_move_player == PLAYER_BLACK))
        return;
    struct board_spot original = board->data[i_rank][i_file];

    // Swap
    board->data[rank][file] = original;

    // Make empty piece

    struct board_spot empty = {
        EMPTY_SPOT,
        PLAYER_NONE};

    board->data[i_rank][i_file] = empty;

    update_threat_range(board);

    board->data[rank][file] = new;
    board->data[i_rank][i_file] = original;
}

void test_move_hv(struct chess_board *board, int rank, int file, enum chess_player color, bool *legal_moves, int king_rank, int king_file)
{
    // Update ranks

    // Above the piece
    for (int i = 0; i < 7 - rank; i++)
    {
        move_possible(board, rank, file, rank + i + 1, file, legal_moves, king_rank, king_file);
        if (has_piece(board, rank + i + 1, file, color))
            break;
    }

    // Below the piece

    for (int i = 0; i < rank; i++)
    {
        move_possible(board, rank, file, rank - i - 1, file, legal_moves, king_rank, king_file);
        if (has_piece(board, rank - i - 1, file, color))
            break;
    }

    // Update files

    // Left side
    for (int i = 0; i < file; i++)
    {
        move_possible(board, rank, file, rank, file - i - 1, legal_moves, king_rank, king_file);
        if (has_piece(board, rank, file - i - 1, color))
            break;
    }

    // Right side
    for (int i = 0; i < 7 - file; i++)
    {
        move_possible(board, rank, file, rank, file + i + 1, legal_moves, king_rank, king_file);
        if (has_piece(board, rank, file + i + 1, color))
            break;
    }
}

void test_move_diagonal(struct chess_board *board, int rank, int file, enum chess_player color, bool *legal_moves, int king_rank, int king_file)
{
    // Right side diagonals
    // take this to be the x axis, adding the values to the rank/file

    // Top right
    for (int i = 0; i < 8 - file; i++)
    {
        move_possible(board, rank, file, rank + i + 1, file + i + 1, legal_moves, king_rank, king_file);
        if (has_piece(board, rank + i + 1, file + i + 1, color))
            break;
    }

    // Bottom right
    for (int i = 0; i < 8 - file; i++)
    {
        move_possible(board, rank, file, rank - i - 1, file + i + 1, legal_moves, king_rank, king_file);
        if (has_piece(board, rank - i - 1, file + i + 1, color))
            break;
    }

    // Left side diagonals
    // Top left
    for (int i = 0; i < file; i++)
    {
        move_possible(board, rank, file, rank + i + 1, file - i - 1, legal_moves, king_rank, king_file);
        if (has_piece(board, rank + i + 1, file - i - 1, color))
            break;
    }

    // Bottom left
    for (int i = 0; i < file; i++)
    {
        move_possible(board, rank, file, rank - i - 1, file - i - 1, legal_moves, king_rank, king_file);
        if (has_piece(board, rank - i - 1, file - i - 1, color))
            break;
    }
}

bool legal_moves_remaining(struct chess_board *board, int king_rank, int king_file)
{
    bool legal_moves = false;

    for (int rank = 0; rank < 8; rank++)
    {
        for (int file = 0; file < 8; file++)
        {
            if (legal_moves)
                return true;

            struct board_spot spot = board->data[rank][file];

            if (spot.piece_color == board->next_move_player)
            {
                enum chess_player piece_color = spot.piece_color;

                // Create a fake move and see if it is possible, if so, legal moves will become true
                switch (spot.piece_type)
                {
                case PIECE_PAWN:
                    int rank_index = rank + (spot.piece_color == PLAYER_WHITE ? 1 : -1);

                    // Capturing

                    if (has_piece(board, rank_index, file - 1, piece_color))
                        move_possible(board, rank, file, rank_index, file - 1, &legal_moves, king_rank, king_file);

                    if (has_piece(board, rank_index, file + 1, piece_color))
                        move_possible(board, rank, file, rank_index, file + 1, &legal_moves, king_rank, king_file);

                    // Pawns in home row can move both directions
                    if ((rank == 1 && piece_color == PLAYER_WHITE) || (rank == 6 && piece_color == PLAYER_BLACK))
                    {
                        if (!has_piece(board, rank_index, file, piece_color))
                            move_possible(board, rank, file, rank_index, file, &legal_moves, king_rank, king_file);
                        rank_index = rank + (spot.piece_color == PLAYER_WHITE ? 2 : -2);
                        if (!has_piece(board, rank_index, file, piece_color))
                            move_possible(board, rank, file, rank_index, file, &legal_moves, king_rank, king_file);
                    }

                    break;
                case PIECE_BISHOP:
                    // break;
                    test_move_diagonal(board, rank, file, piece_color, &legal_moves, king_rank, king_file);
                    break;
                case PIECE_ROOK:
                    // break;
                    test_move_hv(board, rank, file, piece_color, &legal_moves, king_rank, king_file);
                    break;
                case PIECE_QUEEN:
                    // break;
                    test_move_hv(board, rank, file, piece_color, &legal_moves, king_rank, king_file);
                    test_move_diagonal(board, rank, file, piece_color, &legal_moves, king_rank, king_file);
                    break;
                case PIECE_KING:
                    // break;
                    for (int i = 0; i < 3; i++)
                    {
                        if (!has_piece(board, rank + 1, file - 1 + i, piece_color))
                            move_possible(board, rank, file, rank + 1, file - 1 + i, &legal_moves, king_rank, king_file);
                        if (!has_piece(board, rank - 1, file - 1 + i, piece_color))
                            move_possible(board, rank, file, rank - 1, file - 1 + i, &legal_moves, king_rank, king_file);
                    }
                    if (!has_piece(board, rank, file - 1, piece_color))
                        move_possible(board, rank, file, rank, file - 1, &legal_moves, king_rank, king_file);
                    if (!has_piece(board, rank, file + 1, piece_color))
                        move_possible(board, rank, file, rank, file + 1, &legal_moves, king_rank, king_file);

                    break;
                case PIECE_KNIGHT:
                    // Above knight
                    int up_occ[2] = {0, 0};

                    for (int i = 0; i < 2; i++)
                    {
                        if (has_piece(board, rank + i + 1, file, piece_color))
                        {
                            up_occ[i] = 1;
                        }
                    }

                    // The first above knight
                    if (!up_occ[0])
                    {
                        // Left/right sides
                        move_possible(board, rank, file, rank + 1, file + 2, &legal_moves, king_rank, king_file);
                        move_possible(board, rank, file, rank + 1, file - 2, &legal_moves, king_rank, king_file);

                        // Second above knight
                        if (!up_occ[1])
                        {
                            move_possible(board, rank, file, rank + 2, file + 1, &legal_moves, king_rank, king_file);
                            move_possible(board, rank, file, rank + 2, file - 1, &legal_moves, king_rank, king_file);
                        }
                    }

                    // Below knight
                    int down_occ[2] = {0, 0};

                    for (int i = 0; i < 2; i++)
                    {
                        if (has_piece(board, rank - i - 1, file, piece_color))
                        {
                            down_occ[i] = 1;
                        }
                    }

                    // The first below knight
                    if (!down_occ[0])
                    {
                        // Left/right sides
                        move_possible(board, rank, file, rank - 1, file + 2, &legal_moves, king_rank, king_file);
                        move_possible(board, rank, file, rank - 1, file - 2, &legal_moves, king_rank, king_file);

                        // Second below knight
                        if (!down_occ[1])
                        {
                            move_possible(board, rank, file, rank - 2, file + 1, &legal_moves, king_rank, king_file);
                            move_possible(board, rank, file, rank - 2, file - 1, &legal_moves, king_rank, king_file);
                        }
                    }
                }
            }
        }
    }

    return legal_moves;
}

void board_summarize(struct chess_board *board)
{
    for (int rank = 0; rank < 8; rank++)
    {
        for (int file = 0; file < 8; file++)
        {
            struct board_spot spot = board->data[rank][file];
            enum chess_player other_player = board->next_move_player == PLAYER_WHITE ? PLAYER_BLACK : PLAYER_WHITE;

            // Piece is king belonging to the next player
            if (spot.piece_type == PIECE_KING && spot.piece_color == board->next_move_player)
            {
                // If the king is threatened
                if ((spot.black_threatened == true && board->next_move_player == PLAYER_WHITE) || (spot.white_threatened == true && board->next_move_player == PLAYER_BLACK))
                {
                    if (legal_moves_remaining(board, rank, file) == false)
                    {
                        printf("%s wins by checkmate", player_string(other_player));
                    }
                    else
                        printf("game incomplete");
                }
                // If king is not threatened
                else
                {
                    if (legal_moves_remaining(board, rank, file) == false)
                    {
                        printf("draw by stalemate");
                    }
                    else
                        printf("game incomplete");
                }
            }
        }
    }
}
