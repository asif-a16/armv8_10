#include "get_moves.h"
#include "bishop_moves.h"
#include "pawn_moves.h"
#include "rook_moves.h"
#include "queen_moves.h"
#include "knight_moves.h"
#include "king_moves.h"
#include <stdlib.h>


FixedArray getPossibleMoves(piece_t *board, int pos, int prevMove) {
    FixedArray emptyArray = { .size = 0 };

    switch (board[pos]) {
        case P:
        case p:
            return pMoves(board,pos,prevMove);

        case Q:
        case q:
            return qMoves(board, pos);

        case N:
        case n:
            return nMoves(board, pos);

        case R:
        case r:
            return rMoves(board, pos);

        case B:
        case b:
            return bMoves(board, pos);

        case K:
        case k:
            return kMoves(board, pos);

        default:
            return emptyArray;
    }
}

FixedArraySmall getEndpoints(piece_t *board, int pos, int prevMove){
    FixedArraySmall emptyArray = { .size = 0 };

    switch (board[pos]) {
        case P:
        case p:
            return pEndpoints(board,pos,prevMove);

        case Q:
        case q:
            return qEndpoints(board, pos);

        case N:
        case n:
            return nEndpoints(board, pos);

        case R:
        case r:
            return rEndpoints(board, pos);

        case B:
        case b:
            return bEndpoints(board, pos);

        case K:
        case k:
            return kEndpoints(board, pos);

        default:
            return emptyArray;
    }
}

FixedArrayLarge allEndpoints(piece_t *board, int currentPlayer, int prev) {
    FixedArrayLarge endpoints;
    initFixedArrayLarge(&endpoints);

    for (int i = 0; i < FULL_BOARD_SIZE; i++) {
        int currentPiece = board[i];
        if (currentPiece & 0b10000) {
            continue;
        }
        if ((currentPlayer && (currentPiece&0b1000)) || (!currentPlayer && !(currentPiece&0b1000))) {
            FixedArraySmall possiblePieceMoves = getEndpoints(board, i, prev);
            mergeEndpoints(&endpoints,&possiblePieceMoves);
        }
    }
    return endpoints;
}

char* getPlayerInput(char *string) {
    static char move[6];
    printf("%s",string);
    scanf("%2s", move);

    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
    return move;
}

int check_in_range(int pos) {
    return (pos > 63 || pos < 0);
}

int calculatePos(int rank, char file) {
    return (rank - 1) * 8 + file - 'a';
}

void copyBoard(piece_t dest[64], const piece_t src[64]){
    for(int i = 0; i < 64; i++){
        dest[i] = src[i];
    }
}

void printCurrentPlayer(GameState *state) {
    if (state->currentPlayer) { printf("Current player is black\n"); }
    else printf("Current player is white\n");
}

// Returns a valid move which doesn't leave the king in check
Move getValidMove(GameState *state) {
    Move moveResult;
    char startFile, endFile;
    char startRank, endRank;
    int strtPos,endPos;

    while (true) {

        printf("=========================================\n\n");

        // ====== DO NOT REMOVE THESE UNTIL WE FULLY PORT TO RASPBERRY PI =================================
        printGameState(state);
        printCurrentPlayer(state);

        char *stateString = state->history.fenPositions[state->history.size - 1];
        printf("History size: %d\n", state->history.size);
        printf("Current state: %s\n", stateString);
        printf("Number of times occurred in history: %d\n\n", countFenOccurrences(&state->history, stateString));
        // ============================== DO NOT REMOVE ===================================================

        bool restart = false;

        char *start_move = getPlayerInput("Enter piece's board position, or type '0' to request a draw, or '1' to resign: ");
        printf("\n");

        if (start_move[0] == '0') {
            char *draw_offer = getPlayerInput("Opponent, do you agree to a draw? '0' for no, '1' for yes: ");
            printf("\n");
            if(draw_offer[0] == '1'){
                state->endReason = Draw;
                evaluateGameTermination(state);
                exit(EXIT_SUCCESS);
            } else {
                printf("Draw offer declined.\n");
                continue;
            }
        } else if (start_move[0] == '1') {
            state->endReason = Resignation;
            evaluateGameTermination(state);
            exit(EXIT_SUCCESS);
        }

        startFile = start_move[0];
        startRank = start_move[1] - '0';
        strtPos = calculatePos(startRank, startFile);

        //checks if location is in range
        if (check_in_range(strtPos)) {
            printf("bruh please give valid range\n\n");
            continue;
        }

        // checks if there actually is a piece at location
        if ((state->board[strtPos]) & 0b10000) {
            printf("bro theres nothing there to move\n\n");
            continue;
        }

        //checks colour is correct
        bool isBlack = (state->board[strtPos] & 0b1000) != 0;
        bool isSameColour = isBlack == state->currentPlayer;
        if (!isSameColour) {
            printf("bruh that's not your colour bro...\n\n");
            continue;
        }
        FixedArray possibleMoves = getPossibleMoves(state->board, strtPos, state->previousMove);
        FixedArray validmoves;
        initFixedArray(&validmoves);

        switch (state->board[strtPos]) {
            case K: {
                if (whiteCanCastleShort(*state)) { addElement(&possibleMoves, 6); }
                if (whiteCanCastleLong(*state)) { addElement(&possibleMoves, 2); }
                break;
            }
            case k: {
                if (blackCanCastleShort(*state)) { addElement(&possibleMoves, 62); }
                if (blackCanCastleLong(*state)) { addElement(&possibleMoves, 58); }
                break;
            }
            default:
                break;
        }

        // executes all possible moves on virtual board and makes sure they don't leave king in check
        for (int i = 0; i < possibleMoves.size; i++) {
            if (simulateAndValidateMoveSingle(state, strtPos, possibleMoves.array[i])) {
                addElement(&validmoves,possibleMoves.array[i]);
            }
        }

        //------------------------------------------------------
        do {
            print_piece_chosen_Board(state->board, validmoves);
            //prints all possible moves
            printValidMoves(validmoves);
            printf("\n");

            char *end_move = getPlayerInput("Enter where piece goes (type 'xx' to cancel): ");
            printf("\n");

            endFile = end_move[0];
            endRank = end_move[1] - '0';
            endPos = calculatePos(endRank, endFile);

            if (end_move[0] == 'x' && end_move[1] == 'x') {
                restart = true;
                break;
            } else if (check_in_range(endPos)) {
                printf("bruh please give valid range\n\n");
                continue;
            }
            
            
            moveResult.strtPos = strtPos;
            moveResult.pieceToMove = state->board[strtPos];
            moveResult.endPos = endPos;

            if (!isInArray(&validmoves,endPos)) {
                printf("bruh you cant move like that bro\n\n");
                continue;
            } else {
                break;
            }

        } while (true);

        if (restart) {
            continue;
        }

        return moveResult;
    }
}

Move getValidMoveForTest(GameState *state, const char *startSquare, const char *endSquare) {
    Move moveResult;
    char startFile, endFile;
    char startRank, endRank;
    int strtPos,endPos;

    while (true) {

        startFile = startSquare[0];
        startRank = startSquare[1] - '0';
        strtPos = calculatePos(startRank, startFile);

        //checks if location is in range
        if (check_in_range(strtPos)) {
            printf("Not in range\n\n");
            exit(EXIT_FAILURE);
        }

        // checks if there actually is a piece at location
        if ((state->board[strtPos]) & 0b10000) {
            printf("Nothing there to move from %d\n\n", strtPos);
            exit(EXIT_FAILURE);
        }

        //checks colour is correct
        bool isBlack = (state->board[strtPos] & 0b1000) != 0;
        bool isSameColour = isBlack == state->currentPlayer;
        if (!isSameColour) {
            printf("Piece to move not matching current player\n\n");
            exit(EXIT_FAILURE);
        }
        FixedArray possibleMoves = getPossibleMoves(state->board, strtPos, state->previousMove);
        FixedArray validmoves;
        initFixedArray(&validmoves);

        switch (state->board[strtPos]) {
            case K: {
                if (whiteCanCastleShort(*state)) { addElement(&possibleMoves, 6); }
                if (whiteCanCastleLong(*state)) { addElement(&possibleMoves, 2); }
                break;
            }
            case k: {
                if (blackCanCastleShort(*state)) { addElement(&possibleMoves, 62); }
                if (blackCanCastleLong(*state)) { addElement(&possibleMoves, 58); }
                break;
            }
            default:
                break;
        }

        // executes all possible moves on virtual board and makes sure they don't leave king in check
        for (int i = 0; i < possibleMoves.size; i++) {
            if (simulateAndValidateMove(state, strtPos, possibleMoves)) {
                addElement(&validmoves,possibleMoves.array[i]);
            }
        }

        //------------------------------------------------------
        do {

            endFile = endSquare[0];
            endRank = endSquare[1] - '0';
            endPos = calculatePos(endRank, endFile);

            moveResult.strtPos = strtPos;
            moveResult.pieceToMove = state->board[strtPos];
            moveResult.endPos = endPos;

            if (!isInArray(&validmoves,endPos)) {
                printf("The end position is not in the array of possible moves\n\n");
                exit(EXIT_FAILURE);
            } else {
                break;
            }

        } while (true);

        return moveResult;
    }
}