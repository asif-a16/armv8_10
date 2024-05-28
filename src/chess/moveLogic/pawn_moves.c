#include "pawn_moves.h"
#include <stdbool.h>
#include "move_validation.h"

// FixedArray pmove(piece_t *board, piece_t pawn, int pos, int prev, int white) { //Return a list of possible moves for that singular pawn
//     FixedArray validmoves;
//     initFixedArray(&validmoves);
    
//     FixedArray possiblePushes;
//     initFixedArray(&possiblePushes);

//     int possibleCaptures[2];
//     bool pawnHasNotBeenMoved;

//     if (white) {
//         addElement(&possiblePushes, pos+8);
//         possibleCaptures[0] = pos+7;
//         possibleCaptures[1] = pos+9;
//         pawnHasNotBeenMoved = pos >= 8 && pos < 16;
//     } else{
//         addElement(&possiblePushes, pos-8);
//         possibleCaptures[0] = pos-7;
//         possibleCaptures[1] = pos-9;
//         pawnHasNotBeenMoved = pos >= 48 && pos < 56;
//     }

//     if (pawnHasNotBeenMoved) {
//         addElement(&possiblePushes, pos+16);
//         bool isBlocked = false;
//         int squareAheadOfPawn = 0;
//         while (squareAheadOfPawn < 2 && !isBlocked){
//             if(isPawnNotBlocked(board, possiblePushes.array[squareAheadOfPawn])) {
//                 addElement(&validmoves, possiblePushes.array[squareAheadOfPawn]);
//                 squareAheadOfPawn++;
//             } else {
//                 isBlocked = true;
//             }
//         }
//     }
//     for (int i = 0; i < possiblePushes.size; i++){
//         if(isPawnNotBlocked(board, possiblePushes.array[i])) {
//             addElement(&validmoves,possiblePushes.array[i]);
//         }
//     }
//     for (int i = 0; i < sizeof(possibleCaptures)/sizeof(int); i++){
//         if(pawnTake(board,pawn,possibleCaptures[i])) {
//             addElement(&validmoves,possibleCaptures[i]);
//         }
//     }
//     for (int i = 0; i < sizeof(possibleCaptures)/sizeof(int); i++){
//         if(wEnPassant(board,pawn,possibleCaptures[i],prev)) {
//             addElement(&validmoves,possibleCaptures[i]);
//         }
//     }
//     return validmoves;
// }

FixedArray bpmove(piece_t *board, piece_t pawn, int pos, int prev) { //Return a list of possible moves for that singular pawn
    FixedArray validmoves;
    initFixedArray(&validmoves);

    FixedArray possiblePushes;
    initFixedArray(&possiblePushes);
    addElement(&possiblePushes, pos-8);
    int possibleCaptures[] = {pos-7, pos-9};
    int pawnHasNotBeenMoved = pos >= 48 && pos < 56;
    if (pawnHasNotBeenMoved){
        addElement(&possiblePushes,pos-16);
        bool isBlocked = false;
        int squareAheadOfPawn = 0;
        while (squareAheadOfPawn < 2 && !isBlocked){
            if(isPawnNotBlocked(board, possiblePushes.array[squareAheadOfPawn])) {
                addElement(&validmoves,possiblePushes.array[squareAheadOfPawn]);
                squareAheadOfPawn++;
            } else {
                isBlocked = true;
            }
        }
    }
     //safe
    //  printf("size of the array: %d\n",possiblePushes.size);
    //  printf("real: %ld\n",sizeof(possiblePushes)/sizeof(int)-sizeof(int));
    for (int i = 0; i < possiblePushes.size; i++){
        if(isPawnNotBlocked(board, possiblePushes.array[i])) {
            addElement(&validmoves,possiblePushes.array[i]);
        }
        
    }
    //unsafe
    for (int i = 0; i < possiblePushes.size; i++){
        if(pawnTake(board,pawn,possibleCaptures[i])) {
            addElement(&validmoves,possibleCaptures[i]);
        }
    }
    for (int i = 0; i < possiblePushes.size; i++){
        if(bEnPassant(board,pawn,possibleCaptures[i],prev)) {
            addElement(&validmoves,possibleCaptures[i]);
        }
    }
    
    return validmoves;
}