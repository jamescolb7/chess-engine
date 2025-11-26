#ifndef APSC143__BOARD_H
#define APSC143__BOARD_H

enum chess_player
{
    PLAYER_NONE,
    PLAYER_WHITE,
    PLAYER_BLACK,
};

// Gets a lowercase string denoting the player.
const char *player_string(enum chess_player player);

enum chess_piece
{
    EMPTY_SPOT,
    PIECE_PAWN,
    PIECE_KNIGHT,
    PIECE_BISHOP,
    PIECE_ROOK,
    PIECE_QUEEN,
    PIECE_KING,
};

// Gets a lowercase string denoting the piece type.
const char *piece_string(enum chess_piece piece);

//Converting numbers to letters (i.e. 1 is a, 2 is b, etc) and the reverse
const char number_letter(int number);

const int letter_number(char letter);

// Struct type that stores the rank and file
struct board_coordinate
{
    int rank;
    int file;
};

struct board_spot
{
    enum chess_piece piece_type;
    enum chess_player piece_color;
    struct board_coordinate coordinate;
};

struct chess_move
{
    enum chess_piece piece_type;

    // TODO: what other fields are needed?
    struct board_coordinate coordinate;
};

struct chess_board
{
    enum chess_player next_move_player;
    // TODO: what other fields are needed?
    struct board_coordinate starting_square;
    struct board_coordinate ending_square;
    struct board_spot data[8][8];
};

// Initializes the state of the board for a new chess game.
void board_initialize(struct chess_board *board);

// Determine which piece is moving, and complete the move data accordingly.
// Panics if there is no piece which can make the specified move, or if there
// are multiple possible pieces.
void board_complete_move(const struct chess_board *board, struct chess_move *move);

// Apply move to the board. The move must already be complete, i.e., the initial
// square must be known. Panics if the move is not legal in the current board
// position.
void board_apply_move(struct chess_board *board, const struct chess_move *move);

// Classify the state of the board, printing one of the following:
// - game incomplete
// - white wins by checkmate
// - black wins by checkmate
// - draw by stalemate
void board_summarize(const struct chess_board *board);

//Method for displaying the board state (testing only)
void board_print(const struct chess_board *board);

#endif
