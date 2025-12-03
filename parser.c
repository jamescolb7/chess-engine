#include "parser.h"
#include <stdio.h>
#include "panic.h"
#include <stdlib.h>
#include "string.h"
#include "board.h"

bool parse_move(struct chess_move *move)
{
    char *valid_inputs = "QRNBKabcdefghx=12345678O-";
    // Get the first character of the move, ignoring any initial spaces.
    char c;

    // Creates space on the heap for the string which will store the notation input
    char *notation = malloc(sizeof(char) * 2);
    if (notation == NULL)
        return false;
    notation[1] = '\0';
    // Initialises some variables for later use
    bool flag = true;
    bool for_flag;
    int length = 0;

    do
    {
        c = getc(stdin);
        notation[0] = c;
    } while (c == ' ');

    // Check if we are at the end of input.
    if (c == '\n' || c == '\r')
        return false;

    // Sets the type of piece moving based on the first character from the substring 'c'
    switch (notation[0])
    {
    case 'Q':
        move->piece_type = PIECE_QUEEN;
        break;
    case 'R':
        move->piece_type = PIECE_ROOK;
        break;
    case 'N':
        move->piece_type = PIECE_KNIGHT;
        break;
    case 'B':
        move->piece_type = PIECE_BISHOP;
        break;
    case 'K':
        move->piece_type = PIECE_KING;
        break;
    case 'O':
        move->piece_type = PIECE_KING;
        break;
    default:
        if ('a' <= c && c <= 'h')
        {
            move->piece_type = PIECE_PAWN;
            break;
        }
        else
            panicf("parse error at character '%c'\n", c);
    }

    // Takes the rest of the input into the string, dynamically allocating new memory in the string. Stops when it gets to a space, and puts it back in as the spaces will be removed in the next run of parser.
    do
    {
        for_flag = false;
        c = getc(stdin);
        // Checks that the character is a valid input against a list of all valid input characters
        for (int i = 0; i < 25; i++)
        {
            if (valid_inputs[i] == c)
                for_flag = true;
        }
        if (c == ' ' || c == '\n' || c == '\r')
        {
            ungetc(c, stdin);
            flag = false;
        }
        else if (for_flag == true)
        {
            length = strnlen(notation, 1 + length);
            notation = realloc(notation, sizeof(char) * length + 2 * sizeof(char));
            notation[length + 1] = '\0';
            notation[length] = c;
        }
        else if (for_flag == false)
            panicf("Parse error at character %c\n", c);
    } while (flag == true);
    length++;

    // There are only 9 ways of writing out a move in chess, excluding castling it is 7
    // Each type of move has a distinguishing feature, which makes them easy to classify. Knowing the move type also helps with identifying position of rank and file.
    // Each case also uniquely adds to coordinates, and the ambiguous file indicator if present.
    if (strcmp(notation, "O-O") == 0)
    {
        move->move_type = SHORT_CASTLE;
        move->end_coordinate.file = 0;
        move->end_coordinate.rank = 0;
        // Provides Storage for rook movement in castle
        move->castle_check = true;
        move->rook_end_coordinate;
        move->rook_start_coordinate;
        move->ambiguity_identifier = 0;
        move->ambiguity_check = false;
        move->promotion_identifier = EMPTY_SPOT;
        move->promotion_check = false;
        move->en_passant_check = false;
    }
    else if (strcmp(notation, "O-O-O") == 0)
    {
        move->move_type = LONG_CASTLE;
        move->end_coordinate.file = 0;
        move->end_coordinate.rank = 0;
        // Provides storage for rook movement in castle
        move->castle_check = true;
        move->rook_end_coordinate;
        move->rook_start_coordinate;
        move->ambiguity_identifier = 0;
        move->ambiguity_check = false;
        move->promotion_identifier = EMPTY_SPOT;
        move->promotion_check = false;
        move->en_passant_check = false;
    }
    else
    {
        switch (length)
        {
        case 2:
            move->move_type = PAWN_MOVE;
            move->end_coordinate.file = (notation[0] - 'a');
            move->end_coordinate.rank = (notation[1] - '1');
            move->ambiguity_identifier = 0;
            move->ambiguity_check = false;
            move->promotion_identifier = EMPTY_SPOT;
            move->promotion_check = false;
            move->castle_check = false;
            move->en_passant_check = false;
            break;
        case 3:
            move->move_type = PIECE_MOVE_UNAMBIG;
            move->end_coordinate.file = (notation[1] - 'a');
            move->end_coordinate.rank = (notation[2] - '1');
            move->ambiguity_identifier = 0;
            move->ambiguity_check = false;
            move->promotion_identifier = EMPTY_SPOT;
            move->promotion_check = false;
            move->castle_check = false;
            move->en_passant_check = false;
            break;
        case 4:
            if (notation[2] == '=')
            {
                move->move_type = PAWN_MOVE_AND_PROMOTE;
                move->end_coordinate.file = (notation[0] - 'a');
                move->end_coordinate.rank = (notation[1] - '1');
                move->ambiguity_identifier = 0;
                move->ambiguity_check = false;
                move->promotion_identifier = char_piece(notation[3]); // Needs James' function to convert letter into piece type enum
                move->promotion_check = true;
                move->castle_check = false;
                move->en_passant_check = false;
            }
            else if (notation[1] == 'x' && move->piece_type == PIECE_PAWN)
            {
                // Has an Ambiguity Identifier
                move->move_type = PAWN_CAPTURE;
                move->end_coordinate.file = (notation[2] - 'a');
                move->end_coordinate.rank = (notation[3] - '1');
                move->ambiguity_identifier = (notation[0] - 'a');
                move->ambiguity_check = true;
                move->promotion_identifier = EMPTY_SPOT;
                move->promotion_check = false;
                move->castle_check = false;
                move->en_passant_check = false;
                move->captured_pawn_coord;
            }
            else if (notation[1] == 'x')
            {
                move->move_type = PIECE_CAPTURE_UNAMBIG;
                move->end_coordinate.file = (notation[2] - 'a');
                move->end_coordinate.rank = (notation[3] - '1');
                move->ambiguity_identifier = 0;
                move->ambiguity_check = false;
                move->promotion_identifier = EMPTY_SPOT;
                move->promotion_check = false;
                move->castle_check = false;
                move->en_passant_check = false;
                move->captured_pawn_coord;
            }
            else
            {
                // Has an Ambiguity Identifier
                move->move_type = PIECE_MOVE_AMBIG;
                move->end_coordinate.file = (notation[2] - 'a');
                move->end_coordinate.rank = (notation[3] - '1');
                move->ambiguity_identifier = (notation[1] - 'a');
                move->ambiguity_check = true;
                move->promotion_identifier = EMPTY_SPOT;
                move->promotion_check = false;
                move->castle_check = false;
                move->en_passant_check = false;
            }
            break;
        case 5:
            // Has an ambiguity identifier
            move->move_type = PIECE_CAPTURE;
            move->end_coordinate.file = (notation[3] - 'a');
            move->end_coordinate.rank = (notation[4] - '1');
            move->ambiguity_identifier = (notation[1] - 'a');
            move->ambiguity_check = true;
            move->promotion_identifier = EMPTY_SPOT;
            move->promotion_check = false;
            move->castle_check = false;
            move->en_passant_check = false;
            break;
        case 6:
            // Has an ambiguity identifier
            move->move_type = PAWN_CAPTURE_AND_PROMOTE;
            move->end_coordinate.file = (notation[2] - 'a');
            move->end_coordinate.rank = (notation[3] - '1');
            move->ambiguity_identifier = (notation[1] - 'a');
            move->ambiguity_check = true;
            move->promotion_identifier = char_piece(notation[5]); // Needs James' function to convert letter into piece type enum
            move->promotion_check = true;
            move->castle_check = false;
            move->en_passant_check = false;
            break;
        }
    }
    move->previous_move_end;
    move->previous_move_start;
    // Makes sure that the file, rank, and ambiguity identifier are within expected values (0-7 inclusive), and if not returns a parse error of the offending character
    if (move->ambiguity_identifier < 0 || move->ambiguity_identifier > 7)
        panicf("Parse error at character %c", move->ambiguity_identifier + 'a');
    if (move->end_coordinate.file < 0 || move->end_coordinate.file > 7)
        panicf("Parse error at character %c", move->end_coordinate.file + 'a');
    if (move->end_coordinate.rank < 0 || move->end_coordinate.rank > 7)
        panicf("Parse error at character %c", move->end_coordinate.rank + '1');
    // Frees the malloc storage on the heap
    free(notation);
    return (true);
}
