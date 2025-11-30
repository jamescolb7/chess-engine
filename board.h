#include <stdbool.h>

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

enum move_type
{
    PAWN_MOVE,
    PIECE_MOVE_UNAMBIG,
    PIECE_MOVE_AMBIG,
    PAWN_MOVE_AND_PROMOTE,
    PAWN_CAPTURE,
    PIECE_CAPTURE,
    PAWN_CAPTURE_AND_PROMOTE,
    SHORT_CASTLE,
    LONG_CASTLE,
    PIECE_CAPTURE_UNAMBIG,
};

// Capabilities for checking en passant and castling.
struct piece_capabilities
{
    bool just_double_moved;
    bool has_moved;
};

// Gets a lowercase string denoting the piece type.
const char *piece_string(enum chess_piece piece);

// Converting numbers to letters (i.e. 1 is a, 2 is b, etc) and the reverse
const char number_letter(int number);

const int letter_number(char letter);

const enum chess_piece char_piece(char piece);

// Struct type that stores the rank and file
struct board_coordinate
{
    // Coordinates are given for array indecies, i.e. A move to the square e4 would be file = 4, rank = 3, since the arrays index at 0.
    // Rank is a row, and is the NUMERICAL VALUE in the coordinate
    int rank;
    // File is a column, and is the CHARACTER VALUE in the coordinate
    int file;
    // Ambiguity Identifier indicates which file the move started from
};

struct board_spot
{
    enum chess_piece piece_type;
    enum chess_player piece_color;
    struct board_coordinate coordinate;
    // enum chess_player threatened_by;
    bool black_threatened;
    bool white_threatened;
    struct piece_capabilities capabilities;
};



struct chess_move
{
    enum chess_piece piece_type;
    struct board_coordinate end_coordinate;
    struct board_coordinate start_coordinate;
    //Castle Movement
    bool castle_check;
    struct board_coordinate rook_end_coordinate;
    struct board_coordinate rook_start_coordinate;
    // Ambiguity Identifier indicates which file the move started from
    int ambiguity_identifier;
    bool ambiguity_check;
    enum move_type move_type;
    enum chess_piece promotion_identifier;
    bool promotion_check;
    //En Passant special case variables
    bool en_passant_check;
    struct board_coordinate captured_pawn_coord;
    //Previous Move for Illegal move Detection
    struct board_coordinate previous_move_end;
    struct board_coordinate previous_move_start;
    enum chess_player previous_player;
    enum chess_piece previous_piece;
};

struct chess_board
{
    enum chess_player next_move_player;
    // TODO: what other fields are needed?
    // struct board_coordinate starting_square;
    // Board data is done rank, file
    struct board_spot data[8][8];
};

// Initializes the state of the board for a new chess game.
void board_initialize(struct chess_board *board);

// Determine which piece is moving, and complete the move data accordingly.
// Panics if there is no piece which can make the specified move, or if there
// are multiple possible pieces.
void board_complete_move(struct chess_board *board, struct chess_move *move);

// Apply move to the board. The move must already be complete, i.e., the initial
// square must be known. Panics if the move is not legal in the current board
// position.
void board_apply_move(struct chess_board *board, struct chess_move *move);

// Classify the state of the board, printing one of the following:
// - game incomplete
// - white wins by checkmate
// - black wins by checkmate
// - draw by stalemate
void board_summarize(const struct chess_board *board);

// Method for displaying the board state (testing only)
void board_print(const struct chess_board *board);

// Method to check the board for threats, applying which spots are in danger
void update_threat_range(struct chess_board *board);

#endif
