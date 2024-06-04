#include "knight_moves.h"
#include "move_validation.h"

FixedArraySmall nEndpoints(const piece_t *board, int pos) {
    FixedArraySmall endpoints;
    initFixedArraySmall(&endpoints);

    int possibleMoves[] = {pos + 17, pos + 10, pos - 6, pos - 15, pos - 17, pos - 10, pos + 6, pos + 15};

    for (int i = 0; i < sizeof(possibleMoves) / sizeof(int); i++){
        if(validateMove(board, pos, possibleMoves[i]) && possibleMoves[i] >= 0 && possibleMoves[i] < 64) {
            // this if statement condition kinda long :skull: Be my guest if thoust want to make it shorter lmao
            if(((possibleMoves[i] % 8) == ((pos % 8) + 1)) || ((possibleMoves[i] % 8) == ((pos % 8) + 2)) || ((possibleMoves[i] % 8) == ((pos % 8) - 1)) || ((possibleMoves[i] % 8) == ((pos % 8) - 2))) {
                addElementSmall(&endpoints, possibleMoves[i]);
            }
        }
    }
    return endpoints;
}


FixedArray nMoves(const piece_t *board, int pos) {
    FixedArray validMoves;
    initFixedArray(&validMoves);
    FixedArraySmall endpoints = nEndpoints(board,pos);
    cast(&validMoves,&endpoints);
    return validMoves;
}