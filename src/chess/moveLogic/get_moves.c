#include "get_moves.h"
#include "bishop_moves.h"
#include "pawn_moves.h"
#include "rook_moves.h"
#include "queen_moves.h"
#include "knight_moves.h"
#include "king_moves.h"


FixedArray getPossibleMoves(piece_t *board, piece_t piece, int pos, int prevMove) {
    FixedArray emptyArray = { .size = 0 };
    int currentPlayer = (int) (piece & 0b1000);

    switch (piece) {
        case P:
            return allPossibleWhitePawnMoves(board, pos, prevMove);

        case p:
            return allPossibleBlackPawnMoves(board, pos, prevMove);

        case Q:
        case q:
            return allPossibleQueenMoves(board, pos, currentPlayer);

        case N:
        case n:
            return allPossibleKnightMoves(board, piece, pos);

        case R:
        case r:
            return allPossibleRookMoves(board, pos, currentPlayer);

        case B:
        case b:
            return allPossibleBishopMoves(board, pos, currentPlayer);

        case K:
        case k:
            return allPossibleKingMoves(board, piece, pos);

        default:
            return emptyArray;
    }
}

FixedArrayLarge allPossibleMoves(piece_t *board, const int *currentPlayer, int prev) {
    FixedArrayLarge allMovesPossible;
    initFixedArrayLarge(&allMovesPossible);

    for (int i = 0; i < FULL_BOARD_SIZE; i++) {
        int currentPiece = board[i];
        bool isEmpty = currentPiece & 0b10000;
        if (isEmpty) {
            continue;
        }

        bool isBlack = (currentPiece & 0b1000) != 0;
        bool isSameColour = isBlack == *currentPlayer;

        if (isSameColour) {
            FixedArray movesPossibleForCurrentPiece =
                    getPossibleMoves(board, currentPiece, i, prev);

            arrayUnion(&allMovesPossible, &movesPossibleForCurrentPiece);
        }

    }
    return allMovesPossible;
}

char* getPlayerInput(char *string) {
    static char move[6];
    printf("%s",string);
    scanf("%2s", move);

    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
    return move;
}



bool isFileInBoard(char file) {
    return file >= 'a' && file <= 'h';
}

bool isRankInBoard(int rank) {
    return rank >= 1 && rank <= 8;
}

int check_in_range(char file,char rank) {
    return !isFileInBoard(file) || !isRankInBoard(rank);
}

int calculatePos(int rank, char file) {
    return (rank - 1) * 8 + file - 'a';
}

void copyBoard(piece_t dest[64], const piece_t src[64]){
    for(int i = 0; i < 64; i++){
        dest[i] = src[i];
    }
}

Move getValidMove(GameState *state) {
    Move moveResult, tempMove;
    int pieceToMove;
    char startFile, endFile;
    char startRank, endRank;
    int strtPos,endPos;

    while (true) {

        printf("=========================================\n");
        printGameState(state);

        bool restart = false;

        char *start_move = getPlayerInput("enter start piece location: ");
        printf("\n");

        startFile = start_move[0];
        startRank = start_move[1] - '0';
        strtPos = calculatePos(startRank, startFile);
        pieceToMove = state->board[strtPos];

        //checks if location is in range
        if (check_in_range(startFile,startRank)) {
            printf("bruh please give valid range\n\n");
            continue;
        }

        // checks if there actually is a piece at location
        if (pieceToMove & 0b10000) { 
            printf("bro theres nothing there to move\n\n");
            continue;
        }

        //checks colour is correct
        bool isBlack = (pieceToMove & 0b1000) != 0;
        bool isSameColour = isBlack == state->currentPlayer;
        if (!isSameColour) {
            printf("bruh that's not your colour bro...\n\n");
            continue;
        }
        FixedArray possibleMoves = getPossibleMoves(state->board, pieceToMove, strtPos, state->previousMove);
        FixedArray validmoves;
        initFixedArray(&validmoves);

        if (pieceToMove == K) {
            if (whiteCanCastleShort(*state)) {
                addElement(&possibleMoves, 6);
            }
            if (whiteCanCastleLong(*state)) {
                addElement(&possibleMoves, 2);
            }
        } else if (pieceToMove == k) {
            if (blackCanCastleShort(*state)) {
                addElement(&possibleMoves, 62);
            }
            if (blackCanCastleLong(*state)) {
                addElement(&possibleMoves, 58);
            }
        }
        GameState tempState;
        piece_t tempBoard[64];
        for (int i = 0; i < possibleMoves.size; i++){
            copyBoard(tempBoard,state->board);
            tempState.board = tempBoard;
            tempState.currentPlayer = state->currentPlayer;
            tempState.wARookHasMoved = state->wARookHasMoved;
            tempState.wHRookHasMoved = state->wHRookHasMoved;
            tempState.wKingHasMoved = state->wKingHasMoved;
            tempState.bARookHasMoved = state->bARookHasMoved;
            tempState.bHRookHasMoved = state->bHRookHasMoved;
            tempState.bKingHasMoved = state->bKingHasMoved;
            tempState.endReason = state->endReason;
            tempState.previousMove = state->previousMove;
            tempMove.strtPos = strtPos;
            tempMove.pieceToMove = pieceToMove;
            tempMove.startFile = startFile;
            tempMove.startRank = startRank;
            switch (possibleMoves.array[i] % 8){
                case 0: tempMove.endFile = 'a'; break;
                case 1: tempMove.endFile = 'b'; break;
                case 2: tempMove.endFile = 'c'; break;
                case 3: tempMove.endFile = 'd'; break;
                case 4: tempMove.endFile = 'e'; break;
                case 5: tempMove.endFile = 'f'; break;
                case 6: tempMove.endFile = 'g'; break;
                case 7: tempMove.endFile = 'h'; break;
                default: tempMove.endFile = 'a';
            }
            switch (possibleMoves.array[i] / 8){
                case 0: tempMove.endRank = 1; break;
                case 1: tempMove.endRank = 2; break;
                case 2: tempMove.endRank = 3; break;
                case 3: tempMove.endRank = 4; break;
                case 4: tempMove.endRank = 5; break;
                case 5: tempMove.endRank = 6; break;
                case 6: tempMove.endRank = 7; break;
                case 7: tempMove.endRank = 8; break;
                default: tempMove.endRank = 1;
            }
            tempMove.endPos = possibleMoves.array[i];
            executeMove(&tempState,tempMove);
            switchPlayer(&tempState.currentPlayer);
            if (!isInCheck(tempState)) {
                addElement(&validmoves,possibleMoves.array[i]);
            }
        }

        //------------------------------------------------------
        do {
            print_piece_chosen_Board(state->board, validmoves);
            //prints all possble moves
            printf("valid moves: \n");
            printArray(validmoves);
            printf("\n");

            char *end_move = getPlayerInput("enter where piece goes(type 'xx' to cancel): ");
            printf("\n");
            printf("=========================================\n");

            endFile = end_move[0];
            endRank = end_move[1] - '0';
            endPos = calculatePos(endRank, endFile);

            if (end_move[0] == 'x' && end_move[1] == 'x') {
                restart = true;
                break;
            } else if (check_in_range(endFile,endRank)) {
                printf("bruh please give valid range\n\n");
                continue;
            }
            
            
            moveResult.strtPos = strtPos;
            moveResult.pieceToMove = pieceToMove;
            moveResult.startFile = startFile;
            moveResult.endFile = endFile;
            moveResult.startRank = startRank;
            moveResult.endRank = endRank;
            moveResult.endPos = endPos;

            // switch (validateMove(state->board, moveResult.pieceToMove, moveResult.endPos))
            // {
            // case 0:
            //     printf("bruh thats your piece bro");
            //     continue;
            
            // default:
            //     break;
            // } 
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
        //--------------------------------------------------
        return moveResult;
    }
}