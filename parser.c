#include "parser.h"
#include <stdio.h>
#include "panic.h"
#include <stdlib.h>
#include "string.h"

bool parse_move(struct chess_move *move)
{
    // Get the first character of the move, ignoring any initial spaces.
    char c;
    
    //Creates space on the heap for the string which will store the notation input
    char *notation=malloc(sizeof(char)*2);
    notation[1]='\0';
    //Initialises some variables for later use
    bool flag=true;
    int length=0;
    
    do
    {
        c = getc(stdin);
        notation[0]=c;
    } while (c == ' ');
    
    // Check if we are at the end of input.
    if (c == '\n' || c == '\r')
        return false;

    //Sets the type of piece moving based on the first character from the substring 'c'
    switch (notation[0])
    {
        case 'Q':
            move->piece_type=PIECE_QUEEN;
            break;
        case 'R':
            move->piece_type=PIECE_ROOK;
            break;
        case 'N':
            move->piece_type=PIECE_KNIGHT;
            break;
        case 'B':
            move->piece_type=PIECE_BISHOP;
            break;
        case 'K':
            move->piece_type=PIECE_KING;
            break;
        default:
            if ('a'<=c<='h')
            {
                move->piece_type=PIECE_PAWN;
                break;
            }
            else
                panicf("parse error at character '%c'\n", c);
    }

    //Takes the rest of the input into the string, dynamically allocating new memory in the string. Stops when it gets to a space, and puts it back in as the spaces will be removed in the next run of parser.
    do
    {
        c=getc(stdin);
        if (c==' '||c=='\n')
        {
            ungetc(c,stdin);
            flag=false;
        }
        else
        {
            length=strnlen(notation,1+length);
            notation=realloc(notation,sizeof(char)*length+2*sizeof(char));
            notation[length+1]='\0';
            notation[length]=c;

        }
    } 
    while (flag==true);
    length++;
    puts(notation);

    
    //There are only 9 ways of writing out a move in chess, excluding castling it is 7
    //Each type of move has a distinguishing feature, which makes them easy to classify. Knowing the move type also helps with identifying position of rank and file.
    //Each case also uniquely adds to coordinates, and the ambiguous file indicator if present.
    if (strcmp(notation,"O-O")==0)
        move->move_type=SHORT_CASTLE;
    else if (strcmp(notation,"O-O-O")==0)
        move->move_type=LONG_CASTLE;
    else
    {
        switch(length)
        {   
            case 2:
                move->move_type=PAWN_MOVE;
                move->coordinate.file=(notation[0]-'a');
                move->coordinate.rank=(notation[1]-'1');
                break;
            case 3:
                move->move_type=PIECE_MOVE_UNAMBIG;
                move->coordinate.file=(notation[1]-'a');
                move->coordinate.rank=(notation[2]-'1');
                break;
            case 4:
                if (notation[2]=='=')
                {
                    move->move_type=PAWN_MOVE_AND_PROMOTE;
                    move->coordinate.file=(notation[0]-'a');
                    move->coordinate.rank=(notation[1]-'1');
                }
                else if (notation[1]=='x')
                {
                    //Has an Ambiguity Identifier
                    move->move_type=PAWN_CAPTURE;
                    move->coordinate.file=(notation[2]-'a');
                    move->coordinate.rank=(notation[3]-'1');
                    move->coordinate.ambiguity_identifier=(notation[0]-'a');
                }
                else
                {
                    //Has an Ambiguity Identifier
                    move->move_type=PIECE_MOVE_AMBIG;
                    move->coordinate.file=(notation[2]-'a');
                    move->coordinate.rank=(notation[3]-'1');
                    move->coordinate.ambiguity_identifier=(notation[1]-'a');
                }
                break;
            case 5:
                //Has an ambiguity identifier
                move->move_type=PIECE_CAPTURE;
                move->coordinate.file=(notation[3]-'a');
                move->coordinate.rank=(notation[4]-'1');
                move->coordinate.ambiguity_identifier=(notation[1]-'a');
                break;
            case 6:
                //Has an ambiguity identifier
                move->move_type=PAWN_CAPTURE_AND_PROMOTE;
                move->coordinate.file=(notation[2]-'a');
                move->coordinate.rank=(notation[3]-'1');
                move->coordinate.ambiguity_identifier=(notation[1]-'a');
                break;
        }
    }
    return(true);
}
